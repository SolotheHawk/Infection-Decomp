// effect.cpp -- effect table, per-effect Main dispatch and the effect spawn helpers

#include "source/effect.h"
#include <math.h>
#include <stdlib.h>
#include "sdk/libvu0.h"
#include "system/system.h"
#include "system/thread.h"
#include "source/effect2.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/sysview.h"
#include "system/syslayer.h"
#include "source/mother.h"
#include "source/camera.h"
#include "source/world_man.h"
#include "source/calc.h"
#include "source/common.h"
#include "source/entctrl.h"
#include "source/gamectrl.h"
#include "source/hit.h"
#include "source/sndlib.h"
#include "source/skill.h"
#include "source/player.h"
#include "source/menu.h"

// math.h lacks these two (orchestrator-owned header)
extern "C" float acosf( float x );
extern "C" float asinf( float x );

// Unit-private scratch type of Main and MainStr (one name, several layouts across units).
static float oneVector[4] = { 1.0f, 1.0f, 1.0f, 0.0f };
static unsigned int effectSerialNum;
static ccEffect effWork[500];
static ccEffect effStrWork[50];
static ccEffect2 effWork2[100];
static ccClutChunk *WoodClt1;
static ccClutChunk *WoodClt2;
static ccAnmChunk *effTCDrillNut;
static ccAnmChunk *effTCDrillAct;
static ccStream *effTCDrillCcs;
static ccEffectCtrl *effc;
static ccEffectCtrl *effcStr;
static float effIV = -4.0f;
static float effSR = 0.8f;
static float panelCamDist = 1000.0f;

ccParticleForceField ccpfSmoke1;
ccParticleForceField ccpfSmoke2;
ccParticleForceField ccpfSmoke3;
ccParticleForceField ccpfSmoke4;
ccParticleGenerator ccpgSmoke( 0, 0, 0, 0, 0 );
ccParticleGenerator ccpgPawSmoke( 0, 0, 0, 0, 0 );
ccParticleGenerator hitPhotonDummyG( 0, 0, 0, 0, 0 );
ccParticleGenerator hitPhotonDummyStrG( 0, 0, 0, 0, 0 );

class S
{
public:
    float tt;
    float dist;
    float tRate;
    sceVu0FVECTOR camPos;
    sceVu0FVECTOR tPos;
};

// invented name: takes a 16-byte-rounded block off the scratchpad stack (retail rounds the size at run time)
static inline void *ccSpadAlloc( unsigned int size )
{
    unsigned int top;

    size = ( size + 15 ) & ~15;
    top = ccSys->spadAdrs;
    ccSys->spadAdrs = top + size;
    return (void *)top;
}

// invented name: sets a sprite's clut (retail inlines it in effHitMarkStr; it takes the clut first)
static inline void SetEffClut( ccEff *e, ccClutChunk *c )
{
    e->tex.clutChunk = c;
}

// invented name: the position of the up-to-date lwMatrix (retail inlines it in ccEffPawSmoke; ccCoord::GetWorldPos
// copies it out instead, which loads the arguments in another order)
static inline float *GetWorldPosPtr( ccCoord *c )
{
    c->SetLWMatrix();
    return c->lwMatrix[3];
}

// invented name: the position of a character (retail inlines it where a generator is tied to a character: the call
// evaluates the position before the generator's bitfield load)
static inline float *CharPosPtr( ccChar *c )
{
    return c->pos;
}

// invented name: the crush effects' shared tail, a generator of the given table entry started at p (retail inlines it in effCrush*, effOpenTrapBox)
static inline void effCrushDust( float *p, int idx )
{
    ccParticleGenerator *gp = new ccParticleGenerator( &particleGeneratorTbl[idx], 0, 0, 0, 0 );

    if ( gp != 0 )
    {
        sceVu0CopyVector( gp->pos, p );
        startParticleGenerator( gp );
    }
}

// invented name: effSmoke with the generator as a parameter (retail inlines this form in ccEffPawSmoke)
static inline int effSmokeGen( float *pos, float *speed, float scale, int life, int id, unsigned short f_in, unsigned short f_out, ccParticleGenerator *gen )
{
    int rn;
    ccParticle *pp;

    rn = rand() >> 3;
    pp = ccParticleSetup( id, pos, (int)( life - 0.5f * life * ( rn % 101 ) / 100.0f ), 0, gen );
    if ( pp )
    {
        sceVu0CopyVector( pp->velocity, speed );
        pp->speed = (float)fabs( sqrtf( sceVu0InnerProduct( pp->velocity, pp->velocity ) ) );
        pp->size = scale;
        pp->scale[1] = scale;
        pp->scale[0] = scale;
        pp->fadeInD = f_in;
        pp->fadeOutD = f_out;
        pp->rotate[3] = ( rn >> 3 ) & 0xfff0;
        return 1;
    }
    return 0;
}

/*
================
ccSetQuaternion
================
*/
void ccSetQuaternion( float *q, float *v, float w )
{
    float t[4];                              // sp+64

    sceVu0ScaleVector( t, v, sin( 0.5f * w ) );
    t[3] = cos( 0.5f * w );
    sceVu0CopyVector( q, t );
}

/*
================
ccQuaternionToMatrix
================
*/
#ifdef NON_MATCHING // 001c2cf0 ccQuaternionToMatrix__FPA4_fPf OPEN: 67 of 91 words, register/schedule: retail inlines it into ccEffect::Main and its out-of-line copy keeps a different float allocation; STALL
void ccQuaternionToMatrix( float (*m)[4], float *q )
{
    float norm;                              // $f1
    float s;                                 // sp+80
    float xx;                                // $f20
    float yy;                                // $f21
    float zz;                                // $f22
    float xy;                                // $f23
    float xz;                                // $f24
    float yz;                                // $f25
    float wx;                                // $f26
    float wy;                                // $f27
    float wz;                                // $f28

    norm = q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3];
    s = 0.0f;
    if ( norm > 0.0f )
    {
        s = 2.0f / norm;
    }
    xx = s * ( q[0] * q[0] );
    yy = s * ( q[1] * q[1] );
    zz = s * ( q[2] * q[2] );
    xy = s * ( q[0] * q[1] );
    xz = s * ( q[0] * q[2] );
    yz = s * ( q[1] * q[2] );
    wx = s * ( q[0] * q[3] );
    wy = s * ( q[1] * q[3] );
    wz = s * ( q[3] * q[2] );
    sceVu0UnitMatrix( m );
    m[0][0] = 1.0f - ( yy + zz );
    m[1][0] = xy + wz;
    m[2][0] = xz - wy;
    m[0][1] = xy - wz;
    m[1][1] = 1.0f - ( xx + zz );
    m[2][1] = yz + wx;
    m[0][2] = xz + wy;
    m[1][2] = yz - wx;
    m[2][2] = 1.0f - ( xx + yy );
}
#endif

/*
================
ccThEffect
================
*/
void ccThEffect( void *data )
{
    ccEffectElementManager *elmMngr;
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    if ( !ccEffectElementManager::m_instance )
    {
        ccEffectElementManager::m_instance = new ccEffectElementManager;
    }
    elmMngr = ccEffectElementManager::m_instance;
    effc = new ccEffectCtrl( 0 );
    tsm->name = "EFFECT";
    tsm->func = ccThEffectDelete;
    tsm->tmng = 0;
    for ( ;; )
    {
        tsm->Breath( 1 );
        effc->Main();
        elmMngr->Main();
    }
}

/*
================
ccThEffectDelete
================
*/
void ccThEffectDelete( void * )
{
    delete effc;
    if ( ccEffectElementManager::m_instance )
    {
        delete ccEffectElementManager::m_instance;
    }
    ccEffectElementManager::m_instance = 0;
}

/*
================
ccThEffectStr
================
*/
void ccThEffectStr( void *data )
{
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    effcStr = new ccEffectCtrl( 1 );
    tsm->name = "EFFECT(STR)";
    tsm->func = ccThEffectStrDelete;
    tsm->tmng = 0;
    for ( ;; )
    {
        tsm->Breath( 1 );
        if ( !strEffectStopFlag )
        {
            effcStr->MainStr();
        }
    }
}

/*
================
ccThEffectStrDelete
================
*/
void ccThEffectStrDelete( void * )
{
    delete effcStr;
}

/*
================
ccEffectCtrl::ccEffectCtrl
================
*/
ccEffectCtrl::ccEffectCtrl( int sw )
{
    int i;
    int j;
    ccStream *ccs;
    ccEffectTbl *et;
    strFlag = sw;
    if ( strFlag )
    {
        et = effectStrTbl;
        for ( i = 0; i < 3; i++ )
        {
            if ( et[i].type != 6 )
            {
                ccs = ccStream::GetCCSAdrs( et[i].ccs );
                adrs[i] = ccs->GetChunkAdrsF( et[i].anm, 0 );
            }
        }
        eff = effStrWork;
        for ( i = 0; i < 50; i++ )
        {
            eff[i].status = 0;
            eff[i].effPtr = 0;
            eff[i].layer = 0;
        }
        ccs = ccStream::GetCCSAdrs( et[0].ccs );
        hitMarkStrClut = (ccClutChunk *)ccs->GetChunkAdrsF( "CLT_x007c1", 0 );
        ccs = ccStream::GetCCSAdrs( et[1].ccs );
        hitRingStrClut1 = (ccClutChunk *)ccs->GetChunkAdrsF( "CLT_x037", 0 );
        hitRingStrClut2 = (ccClutChunk *)ccs->GetChunkAdrsF( "CLT_x037c1", 0 );
        eff2 = 0;
    }
    else
    {
        if ( game->area == 0 )
        {
            et = effectTbl2;
            j = 4;
        }
        else
        {
            et = effectTbl;
            j = 173;
        }
        for ( i = 0; i < j; i++ )
        {
            if ( et[i].type != 6 )
            {
                ccs = ccStream::GetCCSAdrs( et[i].ccs );
                adrs[i] = ccs->GetChunkAdrsF( et[i].anm, 0 );
            }
        }
        if ( game->area != 0 )
        {
            ccs = ccStream::GetCCSAdrs( et[25].ccs );
            WoodClt1 = (ccClutChunk *)ccs->GetChunkAdrsF( "CLT_x036", 0 );
            WoodClt2 = (ccClutChunk *)ccs->GetChunkAdrsF( "CLT_x036c1", 0 );
            ccs = ccStream::GetCCSAdrs( "x703" );
            effTCDrillCcs = ccs;
            effTCDrillNut = (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_x703nut0", 0 );
            effTCDrillAct = (ccAnmChunk *)ccs->GetChunkAdrsF( "ANM_x703atc0", 0 );
        }
        eff = effWork;
        for ( i = 0; i < 500; i++ )
        {
            eff[i].status = 0;
            eff[i].effPtr = 0;
        }
        eff2 = effWork2;
        for ( i = 0; i < 100; i++ )
        {
            eff2[i].status = 0;
            eff2[i].effPtr = 0;
        }
        for ( i = 0; i < 20; i++ )
        {
            effAttributeGuardEntry[i] = 0;
        }
        effSBL = new ccLayer( 60, sysLayer.view );
        effSBL->SetViewFrame( 0.0f, 0.0f, 512.0f, 384.0f );
    }
    ccpfSmoke1.param = &ccpffpSmoke1;
    ccpfSmoke2.param = &ccpffpSmoke2;
    ccpfSmoke3.param = &ccpffpSmoke3;
    ccpfSmoke4.param = &ccpffpSmoke4;
    ccpgSmoke.ff[0] = &ccpfSmoke1;
    ccpgSmoke.ff[1] = &ccpfSmoke2;
    ccpgSmoke.ff[2] = &ccpfSmoke3;
    ccpgPawSmoke.ff[0] = &ccpfSmoke1;
    ccpgPawSmoke.ff[1] = &ccpfSmoke2;
    ccpgPawSmoke.ff[2] = &ccpfSmoke4;
    if ( strFlag )
    {
        hitPhotonDummyStrG.ff[0] = new ccParticleForceField( &hitPhotonDummyF1 );
        hitPhotonDummyStrG.ff[1] = new ccParticleForceField( &hitPhotonDummyF2 );
    }
    else
    {
        hitPhotonDummyG.ff[0] = new ccParticleForceField( &hitPhotonDummyF1 );
        hitPhotonDummyG.ff[1] = new ccParticleForceField( &hitPhotonDummyF2 );
    }
}

/*
================
ccEffectCtrl::~ccEffectCtrl
================
*/
ccEffectCtrl::~ccEffectCtrl()
{
    int i;
    int j;
    ccEffectTbl *et;
    ccThunderBoltElement *bep;
    if ( strFlag )
    {
        j = 50;
        et = effectStrTbl;
    }
    else
    {
        j = 500;
        et = effectTbl;
    }
    for ( i = 0; i < j; i++ )
    {
        if ( eff[i].effPtr )
        {
            switch ( et[eff[i].id].type )
            {
            case 2:
            case 3:
            case 4:
            case 5:
                delete eff[i].effPtr;
                break;
            case 1:
                delete (ccAnm *)eff[i].effPtr;
                break;
            case 0:
                delete (ccClump *)eff[i].effPtr;
                break;
            }
        }
    }
    if ( !strFlag )
    {
        for ( i = 0; i < 100; i++ )
        {
            if ( eff2[i].effPtr )
            {
                switch ( eff2[i].id )
                {
                case 0:
                case 1:
                    bep = (ccThunderBoltElement *)eff2[i].effPtr;
                    if ( bep )
                    {
                        delete bep;
                    }
                    break;
                }
            }
        }
    }
    if ( strFlag )
    {
        if ( hitPhotonDummyStrG.ff[0] )
        {
            delete hitPhotonDummyStrG.ff[0];
        }
        // the original tests ff[0] again before deleting ff[1]
        if ( hitPhotonDummyStrG.ff[0] )
        {
            delete hitPhotonDummyStrG.ff[1];
        }
        hitPhotonDummyStrG.ff[0] = 0;
        hitPhotonDummyStrG.ff[1] = 0;
    }
    else
    {
        if ( hitPhotonDummyG.ff[0] )
        {
            delete hitPhotonDummyG.ff[0];
        }
        // the original tests ff[0] again before deleting ff[1]
        if ( hitPhotonDummyG.ff[0] )
        {
            delete hitPhotonDummyG.ff[1];
        }
        hitPhotonDummyG.ff[0] = 0;
        hitPhotonDummyG.ff[1] = 0;
        delete effSBL;
        effSBL = 0;
    }
}

/*
================
ccEffectCtrl::Main
================
*/
void ccEffectCtrl::Main()
{
    ccLayer *alp;
    int i;
    worldman->SetActiveLayer( 3 );
    for ( i = 0; i < 500; i++ )
    {
        if ( eff[i].status )
        {
            if ( eff[i].layer )
            {
                ccLayer::active = eff[i].layer;
            }
            else
            {
                worldman->SetActiveLayer( 3 );
            }
            eff[i].Main();
        }
    }
    worldman->SetActiveLayer( 3 );
    for ( i = 0; i < 100; i++ )
    {
        if ( eff2[i].status )
        {
            eff2[i].Main();
        }
    }
}

/*
================
ccEffectCtrl::MainStr
================
*/
#ifdef NON_MATCHING // 001c39c0 MainStr__12ccEffectCtrlFv MATCH-PENDING: census, the saved active layer has no recorded local (old)
void ccEffectCtrl::MainStr()
{
    ccLayer *alp;                            // v0
    int i;                                   // s0
    ccLayer *old;

    old = ccLayer::active;
    for ( i = 0; i < 50; i++ )
    {
        if ( eff[i].status )
        {
            alp = eff[i].layer;
            if ( alp )
            {
                ccLayer::active = alp;
            }
            eff[i].MainStr();
        }
    }
    ccLayer::active = old;
}
#endif

/*
================
ccNewEffect
================
*/
ccEffect *ccNewEffect( int e )
{
    return effc->NewEffect( e );
}

/*
================
ccEffect::InitEffect
================
*/
void ccEffect::InitEffect( int effectID, int sw )
{
    int i;
    ccEffectCtrl *cp;
    int t;
    ccVu0ZeroVector( offset );
    ccVu0ZeroVector( rot );
    ccVu0ZeroVector( speed );
    sceVu0CopyVector( scale, oneVector );
    dispSW = 1;
    distSW = 1;
    zyxFlag = 1;
    pauseSW = 0;
    param = 0;
    level = 0;
    id = effectID;
    status = 1;
    flags = 0;
    lifeTime = -1;
    age = 0;
    cnt = 0;
    texAnmPat = 0;
    endFlag = 0;
    rotSpeed[3] = 0;
    rotSpeed[2] = 0;
    rotSpeed[1] = 0;
    rotSpeed[0] = 0;
    velocity = 0;
    transparency = 1.0f;
    sn = effectSerialNum;
    effectSerialNum++;
    targetPtr = 0;
    effPtr = 0;
    posPtr = 0;
    rotPtr = 0;
    linkPtr = 0;
    layer = 0;
    for ( i = 0; i < 4; i++ )
    {
        temp[i].i = 0;
    }
    if ( effectID >= 0 )
    {
        if ( sw )
        {
            t = effectStrTbl[effectID].type;
            cp = effcStr;
        }
        else
        {
            t = effectTbl[effectID].type;
            cp = effc;
        }
        switch ( t )
        {
        case 2:
        case 3:
        case 4:
        case 5:
            effPtr = new ccEff( (ccEffChunk *)cp->adrs[effectID], 1 );
            ( (ccEff *)effPtr )->SetFogSw( 0 );
            break;
        case 1:
            effPtr = new ccAnm;
            ( (ccAnm *)effPtr )->SetAnm( (ccAnmChunk *)cp->adrs[effectID], 0 );
            ( (ccAnm *)effPtr )->SetFogSw( 0 );
            break;
        case 0:
            effPtr = new ccClump( (ccClumpChunk *)cp->adrs[effectID] );
            ( (ccClump *)effPtr )->SetFogSw( 0 );
            break;
        }
    }
}

// invented name: the rotation axis of quaternion q (retail inlines it in ccEffect::Main)
static inline void ccGetQuaternionAxis( float *v, float *q )
{
    float t[4];

    sceVu0ScaleVectorXYZ( t, q, 1.0f / sinf( acosf( q[3] ) ) );
    t[3] = 1.0f;
    sceVu0CopyVector( v, t );
}

// invented name: the quaternion that turns direction a onto direction b (retail inlines it in ccEffect::Main)
static inline void ccSetQuaternionFromVectors( float *q, float *a, float *b )
{
    float t[4];
    float dot;
    float n;
    float k;

    ccVu0ClearVector( q );
    sceVu0OuterProduct( t, a, b );
    dot = sceVu0InnerProduct( a, b );
    n = sqrtf( ( dot + 1.0f ) * 2.0f );
    if ( n == 0.0f )
    {
        q[2] = 1.0f;
        ccSetQuaternion( q, q, DEG2RAD( 0x7fff ) );
    }
    else
    {
        k = 1.0f / n;
        q[0] = t[0] * k;
        q[1] = t[1] * k;
        q[2] = t[2] * k;
        q[3] = n * 0.5f;
    }
}

/*
================
ccEffect::Main
================
*/
#ifdef NON_MATCHING // 001c3e10 Main__8ccEffectFv OPEN: 7966 of 8363 words, inline/call set: size 0x8074 vs 0x82ac, ccQuaternionToMatrix is not inlined, ccLandHitCheck2/effDarkSmoke/effSkillExecCircle/RAD2DEG calls sit at other statement positions, frame 1776 vs 1808
void ccEffect::Main()
{
    S *s;
    ccAnm *anm;
    ccEff *tex;
    ccClump *clump;
    float NO_DISP_FC;
    float RANGE_T;
    float DISP_FC;

    anm = 0;
    tex = 0;
    clump = 0;
    NO_DISP_FC = 7000.0f;
    RANGE_T = 2000.0f;
    DISP_FC = NO_DISP_FC - RANGE_T;
    if ( id >= 0 )
    {
        switch ( effectTbl[id].type )
        {
        case 2:
        case 3:
        case 4:
        case 5:
            tex = (ccEff *)effPtr;
            break;
        case 1:
            anm = (ccAnm *)effPtr;
            break;
        case 0:
            clump = (ccClump *)effPtr;
            break;
        }
    }
    if ( endFlag == 1 )
    {
        status = 0;
        if ( anm )
        {
            delete anm;
        }
        if ( tex )
        {
            delete tex;
        }
        if ( clump )
        {
            delete clump;
        }
        effPtr = 0;
        return;
    }
    s = (S *)ccSpadAlloc( sizeof( S ) );
    s->tt = 1.0f;
    if ( posPtr )
    {
        sceVu0CopyVector( pos, *posPtr );
    }
    if ( rotPtr )
    {
        sceVu0CopyVector( rot, *rotPtr );
    }
    if ( linkPtr )
    {
        sceVu0CopyVector( pos, linkPtr->pos );
        sceVu0CopyVector( rot, linkPtr->rot );
    }
    switch ( id )
    {
    case -15:
    case 9:
    case 10:
    case 11:
    case 15:
    case 16:
    case 17:
    case 18:
    case 25:
    case 26:
    case 27:
    case 28:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 74:
    case 75:
    case 76:
    case 77:
    case 78:
    case 114:
    case 115:
    case 116:
    case 117:
    case 118:
    case 119:
    case 120:
    case 121:
    case 122:
    case 123:
    case 124:
    case 125:
    case 126:
    case 127:
    case 128:
    case 129:
    case 134:
    case 135:
    case 136:
    case 137:
    case 138:
    case 139:
    case 140:
    case 141:
    case 142:
    case 143:
    case 144:
    case 145:
    case 146:
    case 147:
    case 148:
    case 149:
    case 155:
    case 156:
    case 157:
    case 158:
    case 159:
    case 160:
    case 161:
    case 162:
    case 163:
        rot[0] = DEG2RAD( rotSpeed[0] + RAD2DEG( rot[0] ) );
        rot[2] = DEG2RAD( rotSpeed[2] + RAD2DEG( rot[2] ) );
        sceVu0AddVector( pos, pos, speed );
        if ( ( flags & 3 ) != 3 && pos[2] < -500.0f )
        {
            flags |= 3;
            age = cnt = 80;
        }
        pos[3] = 1.0f;
        if ( !( flags & 1 ) )
        {
            speed[2] -= 2.0f;
        }
        break;
    case 5:
        FadeInOut( 10, 3, lifeTime );
        if ( linkPtr )
        {
            sceVu0CopyVector( pos, linkPtr->pos );
            sceVu0CopyVector( rot, linkPtr->rot );
            flags = linkPtr->flags;
            if ( flags == 0 )
            {
                age = cnt = linkPtr->cnt;
            }
        }
        break;
    case 0:
    case 6:
    case 87:
    case 88:
        FadeInOut( 10, 3, lifeTime );
        if ( id != 88 )
        {
            rot[1] = DEG2RAD( RAD2DEG( rot[1] ) + 0x400 );
        }
        if ( ccCheckTarget( targetPtr ) )
        {
            sceVu0CopyVector( posT, targetPtr->pos );
        }
        sceVu0AddVector( pos, posT, offset );
        pos[2] = offset[2];
        pos[3] = 1.0f;
        break;
    case 3:
        if ( cnt < 10 )
        {
            sceVu0ScaleVector( scale, oneVector, (float)cnt * 0.9f / 10.0f + 0.1f );
        }
        else if ( cnt == 10 )
        {
            sceVu0CopyVector( scale, oneVector );
        }
        FadeInOut( 10, 5, lifeTime );
        sceVu0CopyVector( pos, targetPtr->pos );
        pos[2] += offset[2];
        break;
    case 7:
        sceVu0ScaleVector( scale, oneVector, cnt * ( 0.9f - cnt * 0.03f ) + 1.0f );
        FadeOut( 10, lifeTime );
        break;
    case 171:
        sceVu0ScaleVector( scale, oneVector, cnt * ( 2.9f - cnt * 0.03f ) + 1.0f );
        FadeOut( 10, lifeTime );
        break;
    case 172:
        temp[1].f += ( temp[0].f - temp[1].f ) * 0.3f;
        sceVu0ScaleVector( scale, oneVector, temp[1].f );
        FadeOut( 6, lifeTime );
        break;
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
        {
            int LIFTUP = 14;
            int STOP = 17;
            int WAIT = 27;
            int fadeInTime = 6;
            int fadeOutTime = 55;
            float t;
            sceVu0FVECTOR pp;
            sceVu0FMATRIX mm;
            int atr;

            if ( cnt == 0 )
            {
                offset[3] = -500.0f;
                speed[0] = 45.0f;
            }
            else if ( cnt < LIFTUP )
            {
                t = speed[0];
                speed[0] = t - 1.1f;
                offset[3] = offset[3] + t - 1.1f;
            }
            else if ( cnt < STOP )
            {
                t = speed[0];
                speed[0] = t * -0.5f;
                offset[3] = offset[3] + t * -0.5f;
            }
            else if ( cnt < WAIT )
            {
                speed[0] = -10.0f;
            }
            else
            {
                offset[3] = offset[3] + speed[0];
            }
            sceVu0UnitMatrix( mm );
            sceVu0RotMatrix( mm, mm, rot );
            ccVu0ClearVector( pp );
            pp[2] = offset[3];
            sceVu0ApplyMatrix( pp, mm, pp );
            sceVu0AddVector( pos, offset, pp );
            pos[3] = 1.0f;
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
            if ( cnt == LIFTUP )
            {
                switch ( id )
                {
                case 29:
                case 30:
                case 31:
                case 32:
                    atr = 0;
                    break;
                case 33:
                case 34:
                case 35:
                case 36:
                    atr = 1;
                    break;
                case 37:
                case 38:
                case 39:
                case 40:
                    atr = 2;
                    break;
                case 41:
                    atr = 3;
                    break;
                }
                ccVu0ClearVector( pp );
                pp[0] = DEG2RAD( -0x4000 );
                effUpheavalFragment( pos, pp, 40.0f, 6, atr );
                ccVu0ClearVector( pp );
                pp[0] = DEG2RAD( -0x4000 );
                effUpheavalFlash( pos, pp, 40.0f, 6, atr );
            }
        }
        break;
    case 56:
        {
            float SXY = 2.6f;
            float SZ_S = 0.5f;
            float SZ_E = 2.2f;
            int fadeInTime = 3;
            int fadeOutTime = 5;

            scale[0] = scale[1] = SXY;
            scale[2] = SZ_S + cnt * ( ( SZ_E - SZ_S ) / lifeTime );
            rot[2] = DEG2RAD( RAD2DEG( rot[2] ) + 0x333 );
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        }
        break;
    case 57:
    case 58:
    case 59:
    case 60:
    case 61:
    case 62:
    case 63:
    case 164:
    case 165:
        {
            int fadeInTime = 10;
            int fadeOutTime = 15;
            int liftTime = 10;
            int rotStopTime = 20;

            if ( cnt < rotStopTime )
            {
                rot[2] = DEG2RAD( rotSpeed[2] + ( ( rotStopTime - cnt ) * 0x8000 ) / rotStopTime );
            }
            else
            {
                rot[2] = DEG2RAD( rotSpeed[2] );
            }
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
            if ( cnt < liftTime )
            {
                pos[2] = offset[0] + ( offset[1] * cnt ) / 10.0f;
            }
            else
            {
                pos[2] = offset[0] + offset[1];
            }
        }
        break;
    case 64:
        {
            float SXY_S[3] = { 2.2f, 3.0f, 3.8f };
            float SXY_E[3] = { 3.0f, 6.0f, 9.0f };
            float SZ_S[3] = { 0.6f, 0.5f, 0.4f };
            float SZ_E[3] = { 8.0f, 7.0f, 6.0f };
            int fadeInTime = 5;
            int fadeOutTime = 10;
            float sxy_lim;
            float sz_lim;

            sxy_lim = SXY_S[param] + ( level * ( SXY_E[param] - SXY_S[param] ) ) / 5.0f;
            sz_lim = SZ_S[param] + ( level * ( SZ_E[param] - SZ_S[param] ) ) / 5.0f;
            scale[0] = SXY_S[param] + cnt * ( ( SXY_E[param] - SXY_S[param] ) / lifeTime );
            if ( sxy_lim < scale[0] )
            {
                scale[0] = sxy_lim;
            }
            scale[1] = scale[0];
            scale[2] = SZ_S[param] + cnt * ( ( SZ_E[param] - SZ_S[param] ) / lifeTime );
            if ( sz_lim < scale[2] )
            {
                scale[2] = sz_lim;
            }
            if ( param == 1 )
            {
                rot[2] = DEG2RAD( RAD2DEG( rot[2] ) - 0x333 );
            }
            else
            {
                rot[2] = DEG2RAD( RAD2DEG( rot[2] ) + 0x333 );
            }
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        }
        break;
    case 65:
        {
            int fadeInTime = 5;
            int fadeOutTime = 10;
            float sxy_lim;
            float sz_lim;

            sxy_lim = ( level * 1.7f ) / 5.0f + 0.5f;
            sz_lim = ( level * 9.0f ) / 5.0f + 0.0f;
            scale[0] = cnt * ( 1.7f / lifeTime ) + 0.5f;
            if ( sxy_lim < scale[0] )
            {
                scale[0] = sxy_lim;
            }
            scale[1] = scale[0];
            scale[2] = cnt * ( 9.0f / lifeTime ) + 0.0f;
            if ( sz_lim < scale[2] )
            {
                scale[2] = sz_lim;
            }
            rot[2] = DEG2RAD( RAD2DEG( rot[2] ) + 0x333 );
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        }
        break;
    case 79:
        {
            int fadeInTime = 5;
            int fadeOutTime = 5;

            scale[1] = scale[0] = cnt * ( 2.3f / lifeTime ) + 0.5f;
            scale[2] = cnt * ( 1.0f / lifeTime ) + 0.5f;
            rot[2] = DEG2RAD( RAD2DEG( rot[2] ) + 0x444 );
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        }
        break;
    case 80:
        {
            float SXY_S[2] = { 1.0f, 1.0f };
            float SXY_E[2] = { 2.8f, 3.6f };
            float SZ_S[2] = { 1.0f, 1.0f };
            float SZ_E[2] = { 2.1f, 2.3f };
            int fadeInTime = 5;
            int fadeOutTime = 5;
            short ROT_Z[2] = { -2184, 2184 };

            scale[1] = scale[0] = SXY_S[param] + cnt * ( ( SXY_E[param] - SXY_S[param] ) / lifeTime );
            scale[2] = SZ_S[param] + cnt * ( ( SZ_E[param] - SZ_S[param] ) / lifeTime );
            rot[2] = DEG2RAD( ROT_Z[param] + RAD2DEG( rot[2] ) );
            if ( param != 0 )
            {
                pos[2] += 12.6f;
            }
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        }
        break;
    case 81:
        {
            float SXY_S[2] = { 1.0f, 1.0f };
            float SXY_E[2] = { 3.0f, 2.0f };
            float SZ_S[2] = { 1.0f, 1.0f };
            float SZ_M[2] = { 4.5f, 6.8f };
            float SZ_E[2] = { 5.3f, 8.9f };
            int fadeInTime = 5;
            int fadeOutTime = 5;
            short ROT_Z[2] = { -1092, 1092 };

            scale[1] = scale[0] = SXY_S[param] + cnt * ( ( SXY_E[param] - SXY_S[param] ) / lifeTime );
            scale[2] = SZ_S[param] + cnt * ( ( SZ_E[param] - SZ_S[param] ) / lifeTime );
            rot[2] = DEG2RAD( ROT_Z[param] + RAD2DEG( rot[2] ) );
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        }
        break;
    case 82:
        {
            float SXYZ_S[2] = { 0.0f, 2.0f };
            float SXYZ_E[2] = { 2.0f, 0.0f };
            int fadeInTime = 2;
            int fadeOutTime = 15;

            pos[2] += offset[2];
            scale[2] = scale[1] = scale[0] = SXYZ_S[param] + cnt * ( ( SXYZ_E[param] - SXYZ_S[param] ) / lifeTime );
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        }
        break;
    case 83:
        {
            float SXY_S[2] = { 0.5f, 2.5f };
            float SXY_E[2] = { 2.5f, 0.5f };
            int fadeInTime = 5;
            int fadeOutTime = 15;

            scale[1] = scale[0] = SXY_S[param] + cnt * ( ( SXY_E[param] - SXY_S[param] ) / lifeTime );
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        }
        break;
    case 84:
        {
            float SXY_S[2] = { 1.0f, 3.0f };
            float SXY_E[2] = { 3.0f, 1.0f };
            float SZ_S[2] = { 0.2f, 1.2f };
            float SZ_E[2] = { 1.2f, 0.2f };
            int fadeInTime = 5;
            int fadeOutTime = 15;

            scale[1] = scale[0] = SXY_S[param] + cnt * ( ( SXY_E[param] - SXY_S[param] ) / lifeTime );
            scale[2] = SZ_S[param] + cnt * ( ( SZ_E[param] - SZ_S[param] ) / lifeTime );
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        }
        break;
    case 85:
    case 86:
        {
            float SXYZ_S[2] = { 0.0f, 2.0f };
            float SXYZ_E[2] = { 2.0f, 0.0f };
            int fadeInTime[2] = { 2, 12 };
            int fadeOutTime[2] = { 15, 2 };

            pos[2] += offset[2];
            tex->scaleX = tex->scaleY = SXYZ_S[param] + cnt * ( ( SXYZ_E[param] - SXYZ_S[param] ) / lifeTime );
            FadeInOut( fadeInTime[param], fadeOutTime[param], lifeTime );
        }
        break;
    case 89:
        {
            int anmTime = 30;
            int fadeInTime = 5;
            int fadeOutTime = 25;
            float SXY_S[4] = { 0.5f, 0.5f, 0.5f, 0.5f };
            float SXY_E[4] = { 0.6f, 1.5f, 2.0f, 2.5f };
            float SZ_S[4] = { 0.5f, 0.5f, 0.5f, 0.5f };
            float SZ_E[4] = { 0.5625f, 0.625f, 0.6875f, 0.75f };
            short ROT_Z = 0x222;

            if ( temp[0].i == 0 )
            {
                sceVu0AddVector( pos, pos, offset );
            }
            else
            {
                sceVu0AddVector( pos, posT, offset );
            }
            pos[3] = 1.0f;
            rot[2] = DEG2RAD( RAD2DEG( rot[2] ) + ROT_Z );
            scale[1] = scale[0] = SXY_S[param] + cnt * ( ( SXY_E[param] - SXY_S[param] ) / anmTime );
            scale[2] = SZ_S[param] + cnt * ( ( SZ_E[param] - SZ_S[param] ) / anmTime );
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        }
        break;
    case 90:
        {
            int anmCnt;
            int anmTime = 30;
            int fadeInTime = 5;
            int fadeOutTime = 25;
            float SXY_S[2][4] = { { 1.0f, 1.0f, 2.6f, 2.6f }, { 1.0f, 1.0f, 1.0f, 1.0f } };
            float SXY_E[2][4] = { { 1.55f, 1.55f, 6.06f, 6.06f }, { 1.5f, 1.5f, 6.1f, 6.1f } };
            float SZ_S[2][4] = { { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f } };
            float SZ_E[2][4] = { { 3.25f, 5.5f, 7.75f, 10.0f }, { 4.625f, 8.25f, 10.875f, 15.5f } };
            float TRANS_Z[2][4] = { { 50.0f, 60.0f, 70.0f, 80.0f }, { 93.75f, 112.5f, 131.25f, 150.0f } };
            short ROT_Z[2] = { 16384, -16384 };

            anmCnt = cnt;
            if ( anmCnt > anmTime )
            {
                anmCnt = anmTime;
            }
            if ( temp[0].i == 0 )
            {
                sceVu0AddVector( pos, pos, offset );
            }
            else
            {
                sceVu0AddVector( pos, posT, offset );
            }
            pos[2] += ( anmCnt * TRANS_Z[flags][param] ) / anmTime;
            pos[3] = 1.0f;
            rot[2] = DEG2RAD( ROT_Z[flags] / anmTime + RAD2DEG( rot[2] ) );
            scale[1] = scale[0] = SXY_S[flags][param] + cnt * ( ( SXY_E[flags][param] - SXY_S[flags][param] ) / anmTime );
            scale[2] = SZ_S[flags][param] + cnt * ( ( SZ_E[flags][param] - SZ_S[flags][param] ) / anmTime );
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        }
        break;
    case 91:
        {
            int anmCnt;
            int anmTime = 30;
            int fadeInTime = 5;
            int fadeOutTime = 25;
            float SXY_S[4][4] = { { 0.1f, 0.1f, 1.0f, 1.0f }, { 0.1f, 0.1f, 1.0f, 1.0f }, { 0.1f, 0.1f, 1.0f, 1.0f }, { 0.6f, 0.6f, 1.0f, 1.0f } };
            float SXY_E[4][4] = { { 0.525f, 0.05f, 6.0f, 8.0f }, { 0.8f, 0.6f, 6.4f, 6.2f }, { 1.05f, 0.524f, 6.0f, 6.0f }, { 1.0f, 0.524f, 7.0f, 7.0f } };
            float SZ_S[4][4] = { { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f } };
            float SZ_E[4][4] = { { 1.475f, 1.95f, 2.425f, 2.9f }, { 1.6f, 2.2f, 2.8f, 3.4f }, { 1.875f, 2.75f, 3.625f, 4.5f }, { 1.6f, 2.2f, 2.8f, 3.4f } };
            float TRANS_Z[4][4] = { { 56.25f, 67.5f, 78.75f, 90.0f }, { 150.0f, 180.0f, 210.0f, 240.0f }, { 250.0f, 300.0f, 350.0f, 400.0f }, { 350.0f, 420.0f, 490.0f, 560.0f } };
            short ROT_Z[4] = { 16384, -16384, 16384, -16384 };

            anmCnt = cnt;
            if ( anmCnt > anmTime )
            {
                anmCnt = anmTime;
            }
            if ( temp[0].i == 0 )
            {
                sceVu0AddVector( pos, pos, offset );
            }
            else
            {
                sceVu0AddVector( pos, posT, offset );
            }
            pos[2] += ( anmCnt * TRANS_Z[flags][param] ) / anmTime;
            pos[3] = 1.0f;
            rot[2] = DEG2RAD( ROT_Z[flags] / anmTime + RAD2DEG( rot[2] ) );
            scale[1] = scale[0] = SXY_S[flags][param] + cnt * ( ( SXY_E[flags][param] - SXY_S[flags][param] ) / anmTime );
            scale[2] = SZ_S[flags][param] + cnt * ( ( SZ_E[flags][param] - SZ_S[flags][param] ) / anmTime );
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        }
        break;
    case 100:
    case 101:
        tex->scaleX = tex->scaleY = scale[0];
        // fall through
    case 92:
    case 93:
    case 94:
    case 95:
    case 96:
    case 97:
    case 98:
    case 99:
        {
            float r;
            short d;
            int fadeInTime = 5;
            int fadeOutTime = 10;

            velocity += speed[1];
            d = RAD2DEG( ( speed[0] * speed[3] ) / velocity );
            rotSpeed[2] += d;
            r = DEG2RAD( rotSpeed[2] );
            offset[0] = velocity * cosf( r );
            offset[1] = velocity * sinf( r );
            offset[2] += speed[2];
            sceVu0AddVector( pos, posT, offset );
            rot[2] = -r;
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        }
        break;
    case 102:
    case 103:
    case 104:
    case 105:
    case 106:
    case 107:
    case 108:
    case 109:
    case 110:
    case 111:
    case 112:
        {
            int fadeInTime = 20;
            int fadeOutTime = 10;
            int downTime = 20;
            int *sw;
            sceVu0FVECTOR sp;

            sw = (int *)temp[0].i;
            if ( flags == 0 && *sw != 0 && temp[1].i-- < 0 )
            {
                flags = 1;
                if ( !ccCheckTarget( targetPtr ) )
                {
                    ccVu0ZeroVector( speed );
                }
                else
                {
                    sceVu0CopyVector( sp, targetPtr->pos );
                    sp[2] += targetPtr->base->height * 0.5f;
                    sceVu0SubVector( speed, sp, pos );
                    sceVu0Normalize( speed, speed );
                }
            }
            if ( flags == 0 )
            {
                if ( cnt < downTime )
                {
                    pos[2] += speed[2];
                    if ( cnt > 6 )
                    {
                        speed[2] *= effSR;
                    }
                }
                else if ( cnt == downTime )
                {
                    ccVu0ZeroVector( speed );
                }
            }
            else
            {
                velocity += 10.0f;
                sceVu0ScaleVector( sp, speed, velocity );
                sceVu0AddVector( pos, pos, sp );
                pos[3] = 1.0f;
            }
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        }
        break;
    case 113:
        {
            float SXY = 2.6f;
            float SZ_S = 2.5f;
            float SZ_M = 2.2f;
            float SZ_E = 0.5f;
            int fadeInTime = 5;
            int fadeOutTime = 0;
            int szInTime = 5;
            int szOutTime = 15;

            scale[0] = scale[1] = SXY;
            if ( cnt < szInTime )
            {
                scale[2] = ( cnt * ( SZ_M - SZ_S ) ) / szInTime + SZ_S;
            }
            else if ( cnt < lifeTime - szOutTime )
            {
                scale[2] = SZ_M;
            }
            else
            {
                scale[2] = ( ( lifeTime - cnt ) * ( SZ_M - SZ_E ) ) / szOutTime + SZ_E;
            }
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        }
        break;
    case 130:
        {
            float SZ_S = 1.0f;
            float SZ_E = 0.0f;
            float SZ_M = 2.3f;
            float SXY_S = 0.2f;
            float SXY_M = 1.2f;
            float SXY_E = 4.0f;
            int fadeInTime = 5;
            int fadeOutTime = 5;
            int sxyInTime = 10;
            int sxyOutTime = 10;

            if ( cnt < lifeTime - sxyOutTime )
            {
                scale[2] = cnt * ( ( SZ_M - SZ_S ) / ( lifeTime - sxyOutTime ) ) + SZ_S;
            }
            else
            {
                scale[2] = SZ_M - ( sxyOutTime - ( lifeTime - cnt ) ) * ( ( SZ_M - SZ_E ) / sxyOutTime );
            }
            if ( cnt < sxyInTime )
            {
                scale[0] = ( cnt * ( SXY_M - SXY_S ) ) / sxyInTime + SXY_S;
            }
            else if ( cnt < lifeTime - sxyOutTime )
            {
                scale[0] = SXY_M;
            }
            else
            {
                scale[0] = ( ( lifeTime - cnt ) * ( SXY_E - SXY_M ) ) / sxyOutTime + SXY_E;
            }
            scale[1] = scale[0];
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        }
        break;
    case 131:
        {
            float SXZ_S = 0.5f;
            float SXZ_E = 2.5f;
            float SY_S = 0.4f;
            float SY_E = 2.0f;
            int fadeOutTime = 8;

            scale[2] = scale[0] = SXZ_S + cnt * ( ( SXZ_E - SXZ_S ) / lifeTime );
            scale[1] = SY_S + cnt * ( ( SY_E - SY_S ) / lifeTime );
            FadeOut( fadeOutTime, lifeTime );
        }
        break;
    case 150:
    case 151:
    case 152:
    case 153:
    case 154:
        {
            int ttt;
            int fadeInTime = 3;
            int fadeOutTime = 5;
            int startTime = 3;
            short os0;
            short os1;
            int vibrateCycle = 0x3333;
            float vibrateOffset = 0.7f;

            if ( cnt < startTime )
            {
                tex->scaleX = tex->scaleY = 0.0f;
            }
            else
            {
                tex->scaleX = tex->scaleY = 2.5f;
                ttt = cnt - startTime;
                if ( ttt < 4 )
                {
                    FadeIn( fadeInTime, ttt );
                }
                else
                {
                    FadeOut( fadeOutTime, lifeTime );
                }
                sceVu0CopyVector( pos, offset );
                ccTransPosW2CZW( pos, pos, panelCamDist );
                os0 = temp[0].s[0];
                temp[0].i += vibrateCycle;
                os1 = temp[0].s[0];
                pos[2] -= velocity * sinf( DEG2RAD( os1 ) );
                if ( ( os0 >= 0 && os1 < 0 ) || ( os0 < 0 && os1 >= 0 ) )
                {
                    velocity *= vibrateOffset;
                }
                if ( velocity < 0.5f )
                {
                    velocity = 0.0f;
                }
            }
        }
        break;
    case 169:
        {
            int ttt;
            int fadeInTime = 3;
            int fadeOutTime = 5;
            int startTime = 3;
            short os0;
            short os1;
            int vibrateCycle = 0x3333;
            float vibrateOffset = 0.7f;

            if ( cnt < startTime )
            {
                tex->scaleX = tex->scaleY = 0.0f;
            }
            else
            {
                tex->scaleX = tex->scaleY = 2.5f;
                ttt = cnt - startTime;
                if ( ttt < 4 )
                {
                    FadeIn( fadeInTime, ttt );
                }
                else
                {
                    FadeOut( fadeOutTime, lifeTime );
                }
                if ( ccCheckTarget( targetPtr ) )
                {
                    sceVu0CopyVector( posT, targetPtr->pos );
                }
                sceVu0CopyVector( pos, posT );
                sceVu0AddVector( pos, pos, offset );
                pos[3] = 1.0f;
                ccTransPosW2CZW( pos, pos, panelCamDist );
                os0 = temp[0].s[0];
                temp[0].i += vibrateCycle;
                os1 = temp[0].s[0];
                pos[2] -= velocity * sinf( DEG2RAD( os1 ) );
                if ( ( os0 >= 0 && os1 < 0 ) || ( os0 < 0 && os1 >= 0 ) )
                {
                    velocity *= vibrateOffset;
                }
                if ( velocity < 0.5f )
                {
                    velocity = 0.0f;
                }
            }
        }
        break;
    case 2:
        {
            int ttt;
            int fadeInTime = 3;
            int fadeOutTime = 5;
            short os0;
            short os1;
            int vibrateCycle = 0x3333;
            float vibrateOffset = 0.7f;

            if ( cnt < 50 )
            {
                tex->scaleX = tex->scaleY = 0.0f;
            }
            else
            {
                tex->scaleX = tex->scaleY = 3.0f;
                ttt = cnt - 50;
                if ( ttt < 4 )
                {
                    FadeIn( fadeInTime, ttt );
                }
                else
                {
                    FadeOut( fadeOutTime, lifeTime );
                }
                if ( ccCheckTarget( targetPtr ) )
                {
                    sceVu0CopyVector( posT, targetPtr->pos );
                }
                sceVu0CopyVector( pos, posT );
                pos[2] += temp[1].f;
                ccTransPosW2CZW( pos, pos, panelCamDist );
                os0 = temp[0].s[0];
                temp[0].i += vibrateCycle;
                os1 = temp[0].s[0];
                pos[2] -= velocity * sinf( DEG2RAD( os1 ) );
                if ( ( os0 >= 0 && os1 < 0 ) || ( os0 < 0 && os1 >= 0 ) )
                {
                    velocity *= vibrateOffset;
                }
                if ( velocity < 0.5f )
                {
                    velocity = 0.0f;
                }
            }
        }
        break;
    case 132:
    case 133:
        if ( age < lifeTime - 1 && ccCheckTarget( targetPtr ) )
        {
            unsigned short dd;
            float deg;
            sceVu0FVECTOR q;
            sceVu0FVECTOR v;
            sceVu0FMATRIX m;

            if ( cnt > 30 )
            {
                temp[0].s[0] += 0x30;
                if ( temp[0].s[0] > 0x4000 )
                {
                    temp[0].s[0] = 0x4000;
                }
            }
            if ( cnt < 3 )
            {
                sceVu0AddVector( pos, pos, speed );
                pos[3] = 1.0f;
                ccTransPosFW2LW( pos, pos );
            }
            else
            {
                sceVu0CopyVector( v, targetPtr->pos );
                v[2] += targetPtr->base->height * 0.5f;
                ccTransPosFW2LW( v, v );
                ccTransPosFW2LW( q, pos );
                sceVu0SubVector( v, v, q );
                if ( sqrtf( sceVu0InnerProduct( v, v ) ) <= targetPtr->base->width )
                {
                    endFlag = 1;
                    temp[1].i = 0;
                }
                else
                {
                    sceVu0Normalize( v, v );
                    ccSetQuaternionFromVectors( q, v, rot );
                    deg = acosf( q[3] ) * 2.0f;
                    ccGetQuaternionAxis( v, q );
                    dd = RAD2DEG( deg );
                    if ( temp[0].s[0] < dd )
                    {
                        dd = temp[0].s[0];
                    }
                    deg = DEG2RAD( dd );
                    ccSetQuaternion( q, v, deg );
                    ccQuaternionToMatrix( m, q );
                    sceVu0ApplyMatrix( rot, m, rot );
                    sceVu0Normalize( rot, rot );
                    sceVu0ScaleVector( speed, rot, velocity );
                    sceVu0AddVector( pos, pos, speed );
                    pos[3] = 1.0f;
                    ccTransPosFW2LW( pos, pos );
                }
            }
        }
        else
        {
            endFlag = 1;
            temp[1].i = 0;
        }
        break;
    case 166:
        {
            int fadeInTime = 8;
            int fadeOutTime = 10;
            int startTime = 15;
            int animTime = 20;
            int countTime;

            countTime = cnt;
            if ( countTime < startTime )
            {
                tex->scaleX = tex->scaleY = ( ( startTime - countTime ) * 16.0f * 2.0f ) / startTime;
            }
            else if ( countTime > animTime )
            {
                tex->scaleX = tex->scaleY = 2.0f;
                ++texAnmPat;
                if ( texAnmPat >= tex->patNum )
                {
                    texAnmPat = tex->patNum - 1;
                }
            }
            FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        }
        break;
    case 167:
        {
            int fadeOutTime = 10;

            tex->scaleX = tex->scaleY = 2.0f;
            if ( texAnmPat >= tex->patNum )
            {
                texAnmPat = tex->patNum - 1;
            }
            FadeOut( fadeOutTime, lifeTime );
        }
        break;
    case 168:
        {
            float TC_DRILL_RADIUS;
            ccParticleGenerator *gp;
            sceVu0FVECTOR pp;
            sceVu0FVECTOR sp;
            short sd;
            float rd;
            float df;
            float oz;
            float v;
            float t;
            sceVu0FVECTOR op;
            float r;
            float d;

            switch ( flags )
            {
            case 0:
                if ( temp[3].i <= cnt )
                {
                    flags++;
                    offset[3] = pos[2] + 150.0f;
                    speed[2] = 40.0f;
                    texAnmPat = 1;
                    ccVu0ClearVector( pp );
                    pp[0] = DEG2RAD( -0x4000 );
                    sceVu0CopyVector( sp, pos );
                    sp[2] = ( offset[3] - 53.5f ) - 30.0f;
                    effSmmonsFragment( sp, pp, 40.0f, 3, 4 );
                    sceVu0CopyVector( sp, pos );
                    sp[2] += 150.0f;
                    ccSeOn3D( 39, sp );
                    if ( checkCameraShakeRange( sp ) )
                    {
                        cameraShake( 0, 2, 8, 0 );
                    }
                    gp = new ccParticleGenerator( &particleGeneratorTbl[241], 0, 0, 0, 0 );
                    sceVu0CopyVector( gp->pos, sp );
                    startParticleGenerator( gp );
                }
                break;
            case 1:
                pos[2] += speed[2];
                speed[2] -= 3.5f;
                if ( pos[2] <= offset[3] && speed[2] < 0.0f )
                {
                    flags++;
                    texAnmPat = 0;
                    pos[2] = offset[3];
                }
                break;
            case 2:
                if ( cnt > 39 )
                {
                    flags++;
                    cnt = 0;
                }
                break;
            case 3:
                if ( cnt < 5 )
                {
                    rot[2] = DEG2RAD( RAD2DEG( rot[2] ) - 0xccc );
                }
                else
                {
                    flags++;
                    cnt = 0;
                }
                break;
            case 4:
                if ( cnt < 40 )
                {
                    param += 0x100;
                    rd = DEG2RAD( param );
                    oz = pos[2];
                    sceVu0CopyVector( pos, posT );
                    pos[0] += scale[3] * cosf( rd );
                    pos[1] += scale[3] * sinf( rd );
                    pos[2] += scale[3];
                    pos[3] = 1.0f;
                    df = ccLandHitCheck( pos, 0x20000001 );
                    if ( df == pos[2] || fabs( df - oz ) > 100.0 )
                    {
                        pos[2] -= scale[3];
                    }
                    else
                    {
                        pos[2] = df;
                    }
                    pos[2] += 53.5f;
                    rot[2] = DEG2RAD( (short)param - 0x8000 );
                    if ( temp[2].i == 0 && cnt % 25 == 1 )
                    {
                        ccSeOn3D( 100, pos );
                    }
                }
                else
                {
                    flags++;
                    cnt = 0;
                }
                break;
            case 5:
                if ( cnt < 5 )
                {
                    rot[2] = DEG2RAD( RAD2DEG( rot[2] ) + 0xccc );
                }
                else
                {
                    flags++;
                    cnt = 0;
                    rot[2] = DEG2RAD( (short)param - 0x4000 );
                    temp[3].i = ( sn % 5 ) * 10 + 3;
                }
                break;
            case 6:
                if ( temp[3].i <= cnt )
                {
                    flags++;
                    cnt = 0;
                    texAnmPat = 1;
                    speed[2] = 30.0f;
                    t = ( speed[2] / 3.5f ) * 2.0f;
                    v = ( scale[3] - 25.0f ) / t;
                    rd = DEG2RAD( (short)param - 0x8000 );
                    speed[0] = v * cosf( rd );
                    speed[1] = v * sinf( rd );
                    speed[3] = 0.0f;
                    offset[0] = v;
                    offset[3] = ccLandHitCheck( posT, 0x20000001 );
                    ccSeOn3D( 101, pos );
                }
                break;
            case 7:
                sceVu0CopyVector( op, pos );
                sceVu0AddVector( pos, pos, speed );
                sceVu0SubVector( op, pos, op );
                r = asinf( op[2] / sqrtf( sceVu0InnerProduct( op, op ) ) );
                sd = RAD2DEG( r );
                rot[0] = DEG2RAD( 0x4000 - sd );
                speed[2] -= 3.5f;
                if ( ( pos[2] <= offset[3] || pos[2] <= -500.0f ) && speed[2] < 0.0f )
                {
                    flags++;
                    texAnmPat = 0;
                    pos[2] = offset[3];
                    cnt = 0;
                    effSkillBreakSE( pos, 16 );
                    ccMenu->menuNoiz->SetNoizBs( 30 );
                    if ( checkCameraShakeRange( pos ) )
                    {
                        cameraShake( 2, 1, 10, 2 );
                    }
                    ccVu0ClearVector( op );
                    op[0] = DEG2RAD( -0x4000 );
                    effSmokeRock( pos, op, 50.0f, 2, 3, 0 );
                    sceVu0CopyVector( op, pos );
                    op[2] += 20.0f;
                    effFlareRing( op, 1 );
                    gp = new ccParticleGenerator( &particleGeneratorTbl[239], 0, 0, 0, 0 );
                    sceVu0CopyVector( op, pos );
                    op[2] += 20.0f;
                    sceVu0CopyVector( gp->pos, op );
                    startParticleGenerator( gp );
                    gp = new ccParticleGenerator( &particleGeneratorTbl[240], 0, 0, 0, 0 );
                    sceVu0CopyVector( gp->pos, pos );
                    startParticleGenerator( gp );
                }
                break;
            case 8:
            case 9:
                flags++;
                delete (ccAnm *)temp[0].i;
                temp[0].i = 0;
                delete (ccAnm *)temp[1].i;
                temp[1].i = 0;
            default:
                goto done;
            }
            anm = (ccAnm *)temp[texAnmPat].i;
            ccDrawEnv::active->shadowAlpha = 0x80;
            ccDrawEnv::active->shadowLength = 450.0f;
        }
        break;
    }
    if ( !pauseSW && anm )
    {
        ccTransPosFW2LW( pos, pos );
        if ( zyxFlag )
        {
            anm->SetMatrix_PosRotZYXScale( pos, rot, scale );
        }
        else
        {
            anm->SetMatrix_PosRotXYZScale( pos, rot, scale );
        }
        if ( anm->AnimateForward() )
        {
            if ( id == 170 && effCheckAttributeGuardEntry( targetPtr ) != -1 )
            {
                effDelAttributeGuardEntry( targetPtr );
            }
            endFlag = 1;
        }
    }
    if ( !pauseSW )
    {
        cameraGetPos( s->camPos, camID );
        ccTransPosFW2LW( s->tPos, pos );
        if ( ccCheckCameraDeg( pos, 0x3000 ) )
        {
            dispSW = 1;
        }
        else
        {
            dispSW = 0;
        }
        if ( !distSW )
        {
            s->tRate = 1.0f;
        }
        else
        {
            sceVu0SubVector( s->camPos, s->camPos, s->tPos );
            s->dist = sqrtf( sceVu0InnerProduct( s->camPos, s->camPos ) );
            if ( s->dist < NO_DISP_FC )
            {
                s->tRate = ( DISP_FC - s->dist ) / RANGE_T;
                if ( s->tRate < 0.0f )
                {
                    s->tRate = 0.0f;
                }
                if ( s->tRate > 1.0f )
                {
                    s->tRate = 1.0f;
                }
                if ( dispSW && s->tRate == 0.0f )
                {
                    dispSW = 0;
                }
            }
            else
            {
                dispSW = 0;
            }
        }
        if ( anm && dispSW )
        {
            anm->localtp = transparency * s->tRate;
            anm->Draw();
        }
        if ( tex )
        {
            if ( dispSW )
            {
                ccTransPosFW2LW( tex->pos, pos );
                tex->transparency = transparency * s->tRate;
                tex->Draw( texAnmPat );
            }
            switch ( effectTbl[id].type )
            {
            case 3:
                if ( ++texAnmPat >= tex->patNum )
                {
                    endFlag = 1;
                }
                break;
            case 4:
                if ( ++texAnmPat >= tex->patNum )
                {
                    texAnmPat = 0;
                }
                break;
            case 5:
                if ( ++texAnmPat >= tex->patNum )
                {
                    texAnmPat = tex->patNum - 1;
                }
                break;
            }
        }
        if ( clump && dispSW )
        {
            ccTransPosFW2LW( s->tPos, pos );
            if ( zyxFlag )
            {
                clump->SetMatrix_PosRotZYXScale( s->tPos, rot, scale );
            }
            else
            {
                clump->SetMatrix_PosRotXYZScale( s->tPos, rot, scale );
            }
            clump->SetTransparency( transparency * s->tRate );
            clump->Draw();
        }
    }
    if ( !pauseSW && tex )
    {
        switch ( effectTbl[id].type )
        {
        case 3:
            if ( ++texAnmPat >= tex->patNum )
            {
                endFlag = 1;
            }
            break;
        case 4:
            if ( ++texAnmPat >= tex->patNum )
            {
                texAnmPat = 0;
            }
            break;
        case 5:
            if ( ++texAnmPat >= tex->patNum )
            {
                texAnmPat = tex->patNum - 1;
            }
            break;
        }
    }
    switch ( id )
    {
    case 9:
    case 10:
    case 11:
    case 25:
    case 26:
    case 27:
    case 28:
    case -15:
    case 114:
    case 115:
    case 116:
    case 117:
    case 118:
    case 119:
    case 120:
    case 121:
    case 122:
    case 123:
    case 124:
    case 125:
    case 126:
    case 127:
    case 128:
    case 129:
    case 138:
    case 139:
    case 140:
    case 141:
    case 142:
    case 143:
    case 144:
    case 145:
    case 146:
    case 147:
    case 148:
    case 149:
        {
            float zz;
            float DELAY = 10.0f;
            short FADE_TIME = lifeTime - (short)DELAY;

            if ( speed[2] >= -3.0f || ( cnt & 3 ) != ( sn & 3 ) )
            {
                if ( ( cnt & 1 ) && ( flags & 3 ) == 1 )
                {
                    speed[0] *= 0.8f;
                    speed[1] *= 0.8f;
                    speed[2] *= -0.5f;
                    if ( fabs( speed[0] ) < 4.0 )
                    {
                        speed[0] = 0.0f;
                    }
                    if ( fabs( speed[1] ) < 4.0 )
                    {
                        speed[1] = 0.0f;
                    }
                    if ( fabs( speed[2] ) < 8.0 )
                    {
                        speed[2] = 0.0f;
                        flags |= 1;
                    }
                    rotSpeed[0] = (unsigned short)( rotSpeed[0] * 0.8f );
                    rotSpeed[2] = (unsigned short)( rotSpeed[2] * 0.8f );
                    if ( abs( rotSpeed[0] ) < 16 )
                    {
                        rotSpeed[0] = 0;
                    }
                    if ( abs( rotSpeed[2] ) < 16 )
                    {
                        rotSpeed[2] = 0;
                    }
                    if ( speed[0] == 0.0f && speed[1] == 0.0f && speed[2] == 0.0f )
                    {
                        rotSpeed[0] = rotSpeed[2] = 0;
                        age = cnt = FADE_TIME;
                        flags |= 2;
                    }
                }
            }
            else
            {
                zz = ccLandHitCheck2( pos, speed[2] - 20.0f, 0x20000000 );
                if ( ( flags & 1 ) || zz != 9900.0f )
                {
                    pos[2] = zz;
                    speed[0] *= 0.8f;
                    speed[1] *= 0.8f;
                    speed[2] *= -0.5f;
                    if ( fabs( speed[0] ) < 4.0 )
                    {
                        speed[0] = 0.0f;
                    }
                    if ( fabs( speed[1] ) < 4.0 )
                    {
                        speed[1] = 0.0f;
                    }
                    if ( fabs( speed[2] ) < 8.0 )
                    {
                        speed[2] = 0.0f;
                        flags |= 1;
                    }
                    rotSpeed[0] = (unsigned short)( rotSpeed[0] * 0.8f );
                    rotSpeed[2] = (unsigned short)( rotSpeed[2] * 0.8f );
                    if ( abs( rotSpeed[0] ) < 16 )
                    {
                        rotSpeed[0] = 0;
                    }
                    if ( abs( rotSpeed[2] ) < 16 )
                    {
                        rotSpeed[2] = 0;
                    }
                    if ( speed[0] == 0.0f && speed[1] == 0.0f && speed[2] == 0.0f )
                    {
                        rotSpeed[0] = rotSpeed[2] = 0;
                        age = cnt = FADE_TIME;
                        flags |= 2;
                    }
                }
            }
            FadeOut( (int)DELAY, lifeTime );
            break;
        }
    case 155:
    case 156:
    case 157:
    case 158:
    case 159:
    case 160:
    case 161:
    case 162:
    case 163:
        {
            float DELAY = 10.0f;
            short FADE_TIME = lifeTime - (short)DELAY;

            FadeOut( (int)DELAY, FADE_TIME );
            break;
        }
    case 15:
    case 16:
    case 17:
    case 18:
        {
            float zz;
            float DELAY = 10.0f;
            short FADE_TIME = lifeTime - (short)DELAY;

            if ( speed[2] >= -3.0f || ( cnt & 3 ) != ( sn & 3 ) )
            {
                if ( ( cnt & 1 ) && ( flags & 3 ) == 1 )
                {
                    speed[0] *= 0.75f;
                    speed[1] *= 0.75f;
                    speed[2] *= -0.75f;
                    if ( fabs( speed[0] ) < 4.0 )
                    {
                        speed[0] = 0.0f;
                    }
                    if ( fabs( speed[1] ) < 4.0 )
                    {
                        speed[1] = 0.0f;
                    }
                    if ( fabs( speed[2] ) < 8.0 )
                    {
                        speed[2] = 0.0f;
                        flags |= 1;
                    }
                    rotSpeed[0] = (unsigned short)( rotSpeed[0] * 0.75f );
                    rotSpeed[2] = (unsigned short)( rotSpeed[2] * 0.75f );
                    if ( abs( rotSpeed[0] ) < 16 )
                    {
                        rotSpeed[0] = 0;
                    }
                    if ( abs( rotSpeed[2] ) < 16 )
                    {
                        rotSpeed[2] = 0;
                    }
                    if ( speed[0] == 0.0f && speed[1] == 0.0f && speed[2] == 0.0f )
                    {
                        rotSpeed[0] = rotSpeed[2] = 0;
                        age = cnt = FADE_TIME;
                        flags |= 2;
                    }
                }
            }
            else
            {
                zz = ccLandHitCheck2( pos, speed[2] - 20.0f, 0x20000000 );
                if ( ( flags & 1 ) || zz != 9900.0f )
                {
                    pos[2] = zz;
                    speed[0] *= 0.75f;
                    speed[1] *= 0.75f;
                    speed[2] *= -0.75f;
                    if ( fabs( speed[0] ) < 4.0 )
                    {
                        speed[0] = 0.0f;
                    }
                    if ( fabs( speed[1] ) < 4.0 )
                    {
                        speed[1] = 0.0f;
                    }
                    if ( fabs( speed[2] ) < 8.0 )
                    {
                        speed[2] = 0.0f;
                        flags |= 1;
                    }
                    rotSpeed[0] = (unsigned short)( rotSpeed[0] * 0.75f );
                    rotSpeed[2] = (unsigned short)( rotSpeed[2] * 0.75f );
                    if ( abs( rotSpeed[0] ) < 16 )
                    {
                        rotSpeed[0] = 0;
                    }
                    if ( abs( rotSpeed[2] ) < 16 )
                    {
                        rotSpeed[2] = 0;
                    }
                    if ( speed[0] == 0.0f && speed[1] == 0.0f && speed[2] == 0.0f )
                    {
                        rotSpeed[0] = rotSpeed[2] = 0;
                        age = cnt = FADE_TIME;
                        flags |= 2;
                    }
                }
            }
            FadeOut( (int)DELAY, lifeTime );
            break;
        }
    case 87:
    case 88:
    case 6:
    case 0:
        {
            ccParticleGenerator *gp;
            float tp[4];
            float rp[4];
            int sr;
            int rc;

            if ( flags != 0 )
            {
                if ( pos[2] <= temp[0].f )
                {
                    effSkillBreakSE( pos, param );
                    sceVu0CopyVector( tp, pos );
                    tp[2] = temp[0].f;
                    if ( checkCameraShakeRange( tp ) )
                    {
                        cameraShake( 0, 1, 10, 0 );
                    }
                    sr = param & 0x14;
                    if ( sr == 0 )
                    {
                        if ( param & 0x80 )
                        {
                            ccVu0ClearVector( rp );
                            rp[0] = DEG2RAD( -16384 );
                            effDarkSmoke( tp, rp, 45.0f, 9 );
                        }
                    }
                    else
                    {
                        ccVu0ClearVector( rp );
                        rp[0] = DEG2RAD( -16384 );
                        effSmokeRock( tp, rp, 45.0f, 2, 9, -1 );
                    }
                    if ( param == 128 )
                    {
                        rc = 4;
                    }
                    else if ( param == 16 )
                    {
                        rc = 1;
                    }
                    else if ( param == 4 )
                    {
                        rc = 6;
                    }
                    else
                    {
                        rc = 1;
                    }
                    tp[2] += 20.0f;
                    effFlareRing( tp, rc );
                    if ( rc == 1 )
                    {
                        gp = new ccParticleGenerator( &particleGeneratorTbl[91], 0, 0, 0, 0 );
                        sceVu0CopyVector( gp->pos, tp );
                        startParticleGenerator( gp );
                        gp = new ccParticleGenerator( &particleGeneratorTbl[93], 0, 0, 0, 0 );
                        sceVu0CopyVector( gp->pos, tp );
                        startParticleGenerator( gp );
                    }
                    flags = 0;
                    age = cnt = lifeTime - 3;
                }
                else
                {
                    speed[2] -= 3.2f;
                    offset[2] += speed[2];
                }
            }
            break;
        }
    case -14:
        {
            float tp[4];
            ccEffect2 *eff2;
            ccParticleGenerator *gp;
            ccThunderBoltElement *bep;

            if ( cnt == 20 )
            {
                pos[2] = temp[0].f;
                eff2 = effc->NewEffect2( 0 );
                bep = new ccThunderBoltElement( pos, 1, 1.0f, 1, &skillThunderEff );
                eff2->effPtr = bep;
                ccSeOn3D( 0x29, pos );
                effSkillBreakSE( pos, param );
                if ( checkCameraShakeRange( pos ) )
                {
                    cameraShake( 0, 1, 10, 0 );
                }
                sceVu0CopyVector( tp, pos );
                tp[2] += 20.0f;
                effFlareRing( tp, 2 );
                gp = new ccParticleGenerator( &particleGeneratorTbl[190], 0, 0, 0, 0 );
                sceVu0CopyVector( gp->pos, tp );
                startParticleGenerator( gp );
                gp = new ccParticleGenerator( &particleGeneratorTbl[191], 0, 0, 0, 0 );
                sceVu0CopyVector( gp->pos, tp );
                startParticleGenerator( gp );
                age = cnt = lifeTime;
            }
            break;
        }
    case 2:
        {
            ccParticleGenerator *gp;
            float pp[4];

            if ( !ccCheckTarget( targetPtr ) || ( targetPtr->condition.dead != 0 && targetPtr->condition.dead != 5 ) )
            {
                endFlag = 1;
            }
            else
            {
                if ( cnt == 0 )
                {
                    pp[2] = temp[1].f;
                    gp = new ccParticleGenerator( &particleGeneratorTbl[222], 0, 0, 0, 0 );
                    gp->SyncPos( CharPosPtr( targetPtr ) );
                    sceVu0CopyVector( gp->offset, pp );
                    startParticleGenerator( gp );
                }
                else if ( cnt == 15 )
                {
                    pp[2] = temp[1].f;
                    gp = new ccParticleGenerator( &particleGeneratorTbl[223], 0, 0, 0, 0 );
                    gp->SyncPos( CharPosPtr( targetPtr ) );
                    sceVu0CopyVector( gp->offset, pp );
                    startParticleGenerator( gp );
                }
                else if ( cnt == 25 )
                {
                    pp[2] = temp[1].f;
                    gp = new ccParticleGenerator( &particleGeneratorTbl[224], 0, 0, 0, 0 );
                    gp->SyncPos( CharPosPtr( targetPtr ) );
                    sceVu0CopyVector( gp->offset, pp );
                    startParticleGenerator( gp );
                }
                else if ( cnt == 40 )
                {
                    gp = new ccParticleGenerator( &particleGeneratorTbl[225], 0, 0, 0, 0 );
                    gp->SyncPos( CharPosPtr( targetPtr ) );
                    startParticleGenerator( gp );
                    gp = new ccParticleGenerator( &particleGeneratorTbl[226], 0, 0, 0, 0 );
                    gp->SyncPos( CharPosPtr( targetPtr ) );
                    startParticleGenerator( gp );
                }
                else if ( cnt == 50 )
                {
                    ccSeOn3D( 0x54, posT );
                }
            }
            break;
        }
    case 3:
        {
            int fadeInTime = 10;
            int fadeOutTime = 5;

            if ( cnt == fadeInTime )
            {
                speed[2] = ( 20.0f - offset[2] ) / (float)( lifeTime - fadeInTime - fadeOutTime );
            }
            if ( cnt < lifeTime - fadeOutTime )
            {
                offset[2] += speed[2];
            }
            rot[2] = DEG2RAD( RAD2DEG( rot[2] ) + 2048 );
            break;
        }
    case 4:
        {
            ccParticleGenerator *gp;
            float pp[4];

            if ( cnt == 0 )
            {
                effTransferRing( targetPtr, temp[0].f );
            }
            else if ( cnt == 3 )
            {
                effTransferRing( targetPtr, temp[0].f );
            }
            else if ( cnt == 6 )
            {
                effTransferRing( targetPtr, temp[0].f );
            }
            else if ( cnt == 10 )
            {
                pp[2] = temp[0].f;
                gp = new ccParticleGenerator( &particleGeneratorTbl[82], 0, 0, 0, 0 );
                gp->SyncPos( CharPosPtr( targetPtr ) );
                sceVu0CopyVector( gp->offset, pp );
                startParticleGenerator( gp );
            }
            break;
        }
    case -25:
        {
            ccParticleGenerator *gp;
            float pp[4];

            if ( cnt == 0 )
            {
                pp[2] = temp[0].f;
                gp = new ccParticleGenerator( &particleGeneratorTbl[82], 0, 0, 0, 0 );
                gp->SyncPos( CharPosPtr( targetPtr ) );
                sceVu0CopyVector( gp->offset, pp );
                startParticleGenerator( gp );
            }
            break;
        }
    case -1:
    case -2:
    case -3:
        {
            float pp[4];
            int pgt1[3] = { 95, 99, 103 };
            int pgt2[3] = { 97, 101, 105 };
            int pgt3[3] = { 96, 100, 104 };
            int pgt4[3] = { 98, 102, 106 };
            ccParticleGenerator *gp;

            if ( !ccCheckTarget( targetPtr ) )
            {
                endFlag = 1;
            }
            else
            {
                if ( cnt == 30 )
                {
                    gp = new ccParticleGenerator( &particleGeneratorTbl[pgt4[-id - 1]], 0, 0, 0, 0 );
                    pp[2] = temp[0].f;
                    sceVu0CopyVector( gp->offset, pp );
                    gp->SyncPos( CharPosPtr( targetPtr ) );
                    startParticleGenerator( gp );
                }
                else if ( cnt == 55 )
                {
                    gp = new ccParticleGenerator( &particleGeneratorTbl[pgt3[-id - 1]], 0, 0, 0, 0 );
                    pp[2] = temp[0].f;
                    sceVu0CopyVector( gp->offset, pp );
                    gp->SyncPos( CharPosPtr( targetPtr ) );
                    startParticleGenerator( gp );
                }
                else if ( cnt == 12 )
                {
                    gp = new ccParticleGenerator( &particleGeneratorTbl[pgt1[-id - 1]], 0, 0, 0, 0 );
                    pp[2] = temp[0].f;
                    sceVu0CopyVector( gp->offset, pp );
                    gp->SyncPos( CharPosPtr( targetPtr ) );
                    startParticleGenerator( gp );
                    gp = new ccParticleGenerator( &particleGeneratorTbl[pgt2[-id - 1]], 0, 0, 0, 0 );
                    pp[2] = temp[0].f;
                    sceVu0CopyVector( gp->offset, pp );
                    gp->SyncPos( CharPosPtr( targetPtr ) );
                    startParticleGenerator( gp );
                }
            }
            break;
        }
    case -4:
        {
            ccParticleGenerator *gp;

            if ( cnt == 13 || cnt == 20 )
            {
                gp = new ccParticleGenerator( &particleGeneratorTbl[109], 0, 0, 0, 0 );
                sceVu0CopyVector( gp->pos, pos );
                startParticleGenerator( gp );
            }
            break;
        }
    case -5:
        {
            float m[4][4];
            float sp[4];
            float a[4];
            int rn;
            float r;
            float sc;

            sc = 1.8f;
            rn = rand();
            a[0] = 0.0f;
            a[1] = DEG2RAD( ( ( rn >> 3 ) << 8 ) & 0xfc00 );
            a[2] = DEG2RAD( ( rn >> 3 ) % 0x3000 + 0x1000 );
            sceVu0UnitMatrix( m );
            sceVu0RotMatrix( m, m, a );
            ccVu0ClearVector( sp );
            r = ( 100.0f - ( rn >> 19 ) % 20 ) / 100.0f;
            sp[1] = r * -1.0f * 75.0f;
            sceVu0ApplyMatrix( sp, m, sp );
            sceVu0AddVector( sp, sp, pos );
            sp[3] = 1.0f;
            ccParticleExplode( sp, speed, sc, param );
            break;
        }
    case -6:
        {
            ccParticleGenerator *gp;

            if ( cnt == lifeTime )
            {
                gp = new ccParticleGenerator( &particleGeneratorTbl[119], 0, 0, 0, 0 );
                sceVu0CopyVector( gp->pos, pos );
                gp->pTexMod = param;
                startParticleGenerator( gp );
            }
            break;
        }
    case -7:
        {
            ccParticleGenerator *gp;
            float pos[4];

            if ( cnt == 30 )
            {
                gp = new ccParticleGenerator( &particleGeneratorTbl[128], 0, 0, 0, 0 );
                pos[2] = targetPtr->base->height * 0.5f;
                sceVu0CopyVector( gp->offset, pos );
                gp->SyncPos( CharPosPtr( targetPtr ) );
                startParticleGenerator( gp );
            }
            else if ( cnt == 12 )
            {
                gp = new ccParticleGenerator( &particleGeneratorTbl[126], 0, 0, 0, 0 );
                pos[2] = targetPtr->base->height * 0.5f;
                sceVu0CopyVector( gp->offset, pos );
                gp->SyncPos( CharPosPtr( targetPtr ) );
                startParticleGenerator( gp );
                gp = new ccParticleGenerator( &particleGeneratorTbl[127], 0, 0, 0, 0 );
                pos[2] = targetPtr->base->height * 0.5f;
                sceVu0CopyVector( gp->offset, pos );
                gp->SyncPos( CharPosPtr( targetPtr ) );
                startParticleGenerator( gp );
            }
            break;
        }
    case -8:
    case -9:
    case -10:
    case -11:
        ccASSERT( 0 );
        break;
    case 42:
    case 43:
    case 44:
    case 45:
        {
            float zz;
            float DELAY = 10.0f;
            short FADE_TIME = lifeTime - (short)DELAY;

            if ( speed[2] >= -3.0f || ( cnt & 3 ) != ( sn & 3 ) )
            {
                if ( ( cnt & 1 ) && ( flags & 3 ) == 1 )
                {
                    speed[0] *= 0.75f;
                    speed[1] *= 0.75f;
                    speed[2] *= -0.75f;
                    if ( fabs( speed[0] ) < 4.0 )
                    {
                        speed[0] = 0.0f;
                    }
                    if ( fabs( speed[1] ) < 4.0 )
                    {
                        speed[1] = 0.0f;
                    }
                    if ( fabs( speed[2] ) < 8.0 )
                    {
                        speed[2] = 0.0f;
                        flags |= 1;
                    }
                    rotSpeed[0] = (unsigned short)( rotSpeed[0] * 0.75f );
                    rotSpeed[2] = (unsigned short)( rotSpeed[2] * 0.75f );
                    if ( abs( rotSpeed[0] ) < 16 )
                    {
                        rotSpeed[0] = 0;
                    }
                    if ( abs( rotSpeed[2] ) < 16 )
                    {
                        rotSpeed[2] = 0;
                    }
                    if ( speed[0] == 0.0f && speed[1] == 0.0f && speed[2] == 0.0f )
                    {
                        rotSpeed[0] = rotSpeed[2] = 0;
                        age = cnt = FADE_TIME;
                        flags |= 2;
                    }
                }
            }
            else
            {
                zz = ccLandHitCheck2( pos, speed[2] - 20.0f, 0x20000000 );
                if ( ( flags & 1 ) || zz != 9900.0f )
                {
                    pos[2] = zz;
                    speed[0] *= 0.75f;
                    speed[1] *= 0.75f;
                    speed[2] *= -0.75f;
                    if ( fabs( speed[0] ) < 4.0 )
                    {
                        speed[0] = 0.0f;
                    }
                    if ( fabs( speed[1] ) < 4.0 )
                    {
                        speed[1] = 0.0f;
                    }
                    if ( fabs( speed[2] ) < 8.0 )
                    {
                        speed[2] = 0.0f;
                        flags |= 1;
                    }
                    rotSpeed[0] = (unsigned short)( rotSpeed[0] * 0.75f );
                    rotSpeed[2] = (unsigned short)( rotSpeed[2] * 0.75f );
                    if ( abs( rotSpeed[0] ) < 16 )
                    {
                        rotSpeed[0] = 0;
                    }
                    if ( abs( rotSpeed[2] ) < 16 )
                    {
                        rotSpeed[2] = 0;
                    }
                    if ( speed[0] == 0.0f && speed[1] == 0.0f && speed[2] == 0.0f )
                    {
                        rotSpeed[0] = rotSpeed[2] = 0;
                        age = cnt = FADE_TIME;
                        flags |= 2;
                    }
                }
            }
            FadeOut( (int)DELAY, lifeTime );
            break;
        }
    case 46:
    case 47:
    case 48:
    case 49:
        {
            float zz;
            float DELAY = 10.0f;
            short FADE_TIME = lifeTime - (short)DELAY;

            if ( speed[2] >= -3.0f || ( cnt & 3 ) != ( sn & 3 ) )
            {
                if ( ( cnt & 1 ) && ( flags & 3 ) == 1 )
                {
                    speed[0] *= 0.75f;
                    speed[1] *= 0.75f;
                    speed[2] *= -0.75f;
                    if ( fabs( speed[0] ) < 4.0 )
                    {
                        speed[0] = 0.0f;
                    }
                    if ( fabs( speed[1] ) < 4.0 )
                    {
                        speed[1] = 0.0f;
                    }
                    if ( fabs( speed[2] ) < 8.0 )
                    {
                        speed[2] = 0.0f;
                        flags |= 1;
                    }
                    rotSpeed[0] = (unsigned short)( rotSpeed[0] * 0.75f );
                    rotSpeed[2] = (unsigned short)( rotSpeed[2] * 0.75f );
                    if ( abs( rotSpeed[0] ) < 16 )
                    {
                        rotSpeed[0] = 0;
                    }
                    if ( abs( rotSpeed[2] ) < 16 )
                    {
                        rotSpeed[2] = 0;
                    }
                    if ( speed[0] == 0.0f && speed[1] == 0.0f && speed[2] == 0.0f )
                    {
                        rotSpeed[0] = rotSpeed[2] = 0;
                        age = cnt = FADE_TIME;
                        flags |= 2;
                    }
                }
            }
            else
            {
                zz = ccLandHitCheck2( pos, speed[2] - 20.0f, 0x20000000 );
                if ( ( flags & 1 ) || zz != 9900.0f )
                {
                    pos[2] = zz;
                    speed[0] *= 0.75f;
                    speed[1] *= 0.75f;
                    speed[2] *= -0.75f;
                    if ( fabs( speed[0] ) < 4.0 )
                    {
                        speed[0] = 0.0f;
                    }
                    if ( fabs( speed[1] ) < 4.0 )
                    {
                        speed[1] = 0.0f;
                    }
                    if ( fabs( speed[2] ) < 8.0 )
                    {
                        speed[2] = 0.0f;
                        flags |= 1;
                    }
                    rotSpeed[0] = (unsigned short)( rotSpeed[0] * 0.75f );
                    rotSpeed[2] = (unsigned short)( rotSpeed[2] * 0.75f );
                    if ( abs( rotSpeed[0] ) < 16 )
                    {
                        rotSpeed[0] = 0;
                    }
                    if ( abs( rotSpeed[2] ) < 16 )
                    {
                        rotSpeed[2] = 0;
                    }
                    if ( speed[0] == 0.0f && speed[1] == 0.0f && speed[2] == 0.0f )
                    {
                        rotSpeed[0] = rotSpeed[2] = 0;
                        age = cnt = FADE_TIME;
                        flags |= 2;
                    }
                }
            }
            FadeOut( (int)DELAY, lifeTime );
            break;
        }
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
        FadeOut( 5, lifeTime );
        break;
    case 19:
    case 20:
    case 21:
        if ( cnt == 30 )
        {
            ccSeOn3D( 0x4f, pos );
        }
        break;
    case 56:
        {
            float pp[4];

            if ( cnt == 12 )
            {
                effSummonsShockWave( pos, param, level );
            }
            if ( flags == 0 && cnt == 22 )
            {
                ccVu0ClearVector( pp );
                pp[0] = DEG2RAD( -16384 );
                effSmmonsFragment( pos, pp, 40.0f, level * 2 + 6, param );
            }
            break;
        }
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 74:
    case 75:
    case 76:
    case 77:
    case 78:
        {
            float zz;
            float DELAY = 10.0f;
            short FADE_TIME = lifeTime - (short)DELAY;

            if ( speed[2] >= -3.0f || ( cnt & 3 ) != ( sn & 3 ) )
            {
                if ( ( cnt & 1 ) && ( flags & 3 ) == 1 )
                {
                    speed[0] *= 0.75f;
                    speed[1] *= 0.75f;
                    speed[2] *= -0.75f;
                    if ( fabs( speed[0] ) < 4.0 )
                    {
                        speed[0] = 0.0f;
                    }
                    if ( fabs( speed[1] ) < 4.0 )
                    {
                        speed[1] = 0.0f;
                    }
                    if ( fabs( speed[2] ) < 8.0 )
                    {
                        speed[2] = 0.0f;
                        flags |= 1;
                    }
                    rotSpeed[0] = (unsigned short)( rotSpeed[0] * 0.75f );
                    rotSpeed[2] = (unsigned short)( rotSpeed[2] * 0.75f );
                    if ( abs( rotSpeed[0] ) < 16 )
                    {
                        rotSpeed[0] = 0;
                    }
                    if ( abs( rotSpeed[2] ) < 16 )
                    {
                        rotSpeed[2] = 0;
                    }
                    if ( speed[0] == 0.0f && speed[1] == 0.0f && speed[2] == 0.0f )
                    {
                        rotSpeed[0] = rotSpeed[2] = 0;
                        age = cnt = FADE_TIME;
                        flags |= 2;
                    }
                }
            }
            else
            {
                zz = ccLandHitCheck2( pos, speed[2] - 20.0f, 0x20000000 );
                if ( ( flags & 1 ) || zz != 9900.0f )
                {
                    pos[2] = zz;
                    speed[0] *= 0.75f;
                    speed[1] *= 0.75f;
                    speed[2] *= -0.75f;
                    if ( fabs( speed[0] ) < 4.0 )
                    {
                        speed[0] = 0.0f;
                    }
                    if ( fabs( speed[1] ) < 4.0 )
                    {
                        speed[1] = 0.0f;
                    }
                    if ( fabs( speed[2] ) < 8.0 )
                    {
                        speed[2] = 0.0f;
                        flags |= 1;
                    }
                    rotSpeed[0] = (unsigned short)( rotSpeed[0] * 0.75f );
                    rotSpeed[2] = (unsigned short)( rotSpeed[2] * 0.75f );
                    if ( abs( rotSpeed[0] ) < 16 )
                    {
                        rotSpeed[0] = 0;
                    }
                    if ( abs( rotSpeed[2] ) < 16 )
                    {
                        rotSpeed[2] = 0;
                    }
                    if ( speed[0] == 0.0f && speed[1] == 0.0f && speed[2] == 0.0f )
                    {
                        rotSpeed[0] = rotSpeed[2] = 0;
                        age = cnt = FADE_TIME;
                        flags |= 2;
                    }
                }
            }
            FadeOut( (int)DELAY, lifeTime );
            break;
        }
    case -12:
    case -13:
        if ( !ccCheckTarget( targetPtr ) )
        {
            endFlag = 1;
        }
        else if ( age == lifeTime )
        {
            if ( flags == 0 )
            {
                effSkillExecCircle( targetPtr, offset, param, id == -13 );
            }
            else
            {
                effSkillExecSummonsCircle( targetPtr, offset, param, id == -13 );
            }
        }
        break;
    case -16:
        {
            int sw;
            int a;
            int b;

            a = (int)velocity;
            sw = level;
            if ( sw == 4 )
            {
                velocity += 26.0f / lifeTime;
            }
            else if ( sw == 3 )
            {
                velocity += 20.0f / lifeTime;
            }
            else if ( sw == 2 )
            {
                velocity += 14.0f / lifeTime;
            }
            else if ( sw == 1 )
            {
                velocity += 8.0f / lifeTime;
            }
            b = (int)velocity - a;
            for ( ; b != 0; b-- )
            {
                effSkillTornadeObjPos( posT, offset, speed, param );
            }
            break;
        }
    case -17:
        {
            int i;
            float tp[4];
            ccEffect2 *eff2;
            ccEffTimeTbl *ttp;
            ccThunderBoltElement *bep;

            ttp = tornadeThunderTbl[param];
            if ( cnt == (int)(float)ttp[flags].time )
            {
                ccTransPosW2P( tp, posT );
                sceVu0AddVector( tp, tp, offset );
                tp[3] = 1.0f;
                ccTransPosP2W( tp, tp );
                for ( i = ttp[flags].param; i != 0; i-- )
                {
                    eff2 = effc->NewEffect2( 1 );
                    bep = new ccThunderBoltElement( tp, 1, 250.0f, abs( ccRand() & 7 ) + 1, &skillThunderEff2 );
                    eff2->effPtr = bep;
                }
                flags++;
            }
            break;
        }
    case 102:
    case 103:
    case 104:
    case 105:
    case 106:
    case 107:
    case 108:
    case 109:
    case 110:
    case 111:
    case 112:
        {
            float dd;
            float sp[4];
            int *sw;
            int maxFragmentTbl[4] = { 6, 8, 10, 12 };

            if ( flags != 0 )
            {
                sw = (int *)temp[0].i;
                if ( !ccCheckTarget( targetPtr ) )
                {
                    *sw += 1;
                    endFlag = 1;
                }
                else
                {
                    sceVu0CopyVector( sp, targetPtr->pos );
                    sp[2] += targetPtr->base->height * 0.5f;
                    sceVu0SubVector( sp, sp, pos );
                    dd = sqrtf( sceVu0InnerProduct( sp, sp ) );
                    if ( dd < fabs( velocity ) )
                    {
                        *sw += 1;
                        endFlag = 1;
                    }
                }
                if ( endFlag != 1 && lifeTime - 1 <= age )
                {
                    *sw += 1;
                    endFlag = 1;
                }
            }
            break;
        }
    case -18:
        {
            int maxTbl[4] = { 8, 16, 24, 32 };
            float rr;
            float c;
            int td;
            int a;
            int b;

            if ( temp[3].i == 0 )
            {
                a = (int)temp[2].f;
                if ( maxTbl[level] < 20 )
                {
                    c = 1.0f;
                }
                else
                {
                    c = (float)maxTbl[level] / 20.0f;
                }
                temp[2].f += c;
                b = (int)temp[2].f - a;
                while ( b != 0 )
                {
                    rr = cnt * 15.0f;
                    td = (int)( rr * 0.033f );
                    if ( ccCheckTarget( targetPtr ) )
                    {
                        effSkillChargeObj( targetPtr, rr + 100.0f, param, &temp[0].i, cnt >> 1 );
                    }
                    b--;
                    temp[1].i++;
                    if ( maxTbl[level] <= temp[1].i )
                    {
                        temp[3].i = 1;
                    }
                }
            }
            else if ( maxTbl[level] + 1 <= temp[0].i )
            {
                endFlag = 1;
            }
            if ( lifeTime - 2 <= age )
            {
                temp[0].i = 99;
            }
            break;
        }
    case -19:
        {
            ccParticleGenerator *gp;

            if ( ( cnt & 3 ) == 0 )
            {
                if ( flags++ < level )
                {
                    gp = new ccParticleGenerator( &particleGeneratorTbl[211], 0, 0, 0, 0 );
                    gp->SyncPos( *posPtr );
                    startParticleGenerator( gp );
                }
                else
                {
                    endFlag = 1;
                }
            }
            break;
        }
    case -20:
        {
            ccParticleGenerator *gp;

            if ( !ccCheckTarget( targetPtr ) )
            {
                endFlag = 1;
            }
            else
            {
                if ( cnt == 4 )
                {
                    gp = new ccParticleGenerator( &particleGeneratorTbl[214], 0, 0, 0, 0 );
                    gp->SyncPos( CharPosPtr( targetPtr ) );
                    gp->pTexMod = tableAbilityUpS3[checkEffAbilityColor( param )];
                    startParticleGenerator( gp );
                }
                else if ( cnt == 10 )
                {
                    gp = new ccParticleGenerator( &particleGeneratorTbl[215], 0, 0, 0, 0 );
                    gp->SyncPos( CharPosPtr( targetPtr ) );
                    gp->pTexMod = tableAbilityUpS4[checkEffAbilityColor( param )];
                    startParticleGenerator( gp );
                }
                if ( cnt > 10 )
                {
                    endFlag = 1;
                }
            }
            break;
        }
    case -21:
        {
            ccParticleGenerator *gp;
            float p[4];

            if ( !ccCheckTarget( targetPtr ) )
            {
                endFlag = 1;
            }
            else if ( ( cnt - 30 ) % 45 == 0 )
            {
                gp = new ccParticleGenerator( &particleGeneratorTbl[212], 0, 0, 0, 0 );
                gp->SyncPos( CharPosPtr( targetPtr ) );
                gp->pTexMod = tableAbilityUpS1[checkEffAbilityColor( param )];
                startParticleGenerator( gp );
                gp = new ccParticleGenerator( &particleGeneratorTbl[213], 0, 0, 0, 0 );
                gp->SyncPos( CharPosPtr( targetPtr ) );
                ccVu0ZeroVector( p );
                p[2] += 50.0f;
                sceVu0CopyVector( gp->offset, p );
                gp->pTexMod = tableAbilityUpS2[checkEffAbilityColor( param )];
                startParticleGenerator( gp );
            }
            else if ( ( cnt - 30 ) % 45 == 20 )
            {
                gp = new ccParticleGenerator( &particleGeneratorTbl[214], 0, 0, 0, 0 );
                gp->SyncPos( CharPosPtr( targetPtr ) );
                gp->pTexMod = tableAbilityUpS3[checkEffAbilityColor( param )];
                startParticleGenerator( gp );
            }
            break;
        }
    case -22:
        {
            ccParticleGenerator *gp;
            float p[4];

            if ( !ccCheckTarget( targetPtr ) )
            {
                endFlag = 1;
            }
            else if ( ( cnt - 30 ) % 30 == 0 )
            {
                gp = new ccParticleGenerator( &particleGeneratorTbl[220], 0, 0, 0, 0 );
                gp->SyncPos( CharPosPtr( targetPtr ) );
                gp->pTexMod = tableAbilityDownS1[checkEffAbilityColor( param )];
                startParticleGenerator( gp );
                gp = new ccParticleGenerator( &particleGeneratorTbl[221], 0, 0, 0, 0 );
                gp->SyncPos( CharPosPtr( targetPtr ) );
                gp->pTexMod = tableAbilityDownS2[checkEffAbilityColor( param )];
                startParticleGenerator( gp );
                gp = new ccParticleGenerator( &particleGeneratorTbl[219], 0, 0, 0, 0 );
                gp->SyncPos( CharPosPtr( targetPtr ) );
                ccVu0ZeroVector( p );
                p[2] += 50.0f;
                sceVu0CopyVector( gp->offset, p );
                gp->pTexMod = tableAbilityDownS3[checkEffAbilityColor( param )];
                startParticleGenerator( gp );
            }
            break;
        }
    case -23:
        {
            int i;
            int n;
            float f;
            float fc[4];
            float mat[4][4];
            ccParticle *p;

            if ( cnt < 2 )
            {
                for ( i = 0; i < 5; i++ )
                {
                    p = ccParticleSetup( 102, pos, 12, 0, 0 );
                    if ( p )
                    {
                        n = rand() >> 3;
                        ccVu0ZeroVector( fc );
                        f = DEG2RAD( n & 0x7c0 );
                        fc[0] = sinf( f );
                        fc[1] = -1.0f * cosf( f );
                        f = DEG2RAD( ( n >> 3 ) & 0xff00 );
                        sceVu0UnitMatrix( mat );
                        sceVu0RotMatrixY( mat, mat, f );
                        sceVu0ApplyMatrix( fc, mat, fc );
                        sceVu0Normalize( p->dirc, fc );
                        p->dirc[3] = 1.0f;
                        sceVu0UnitMatrix( mat );
                        sceVu0RotMatrixX( mat, mat, rot[0] );
                        sceVu0RotMatrixZ( mat, mat, rot[2] );
                        sceVu0ApplyMatrix( p->dirc, mat, p->dirc );
                        p->dirc[3] = 1.0f;
                        p->speed = 30.0f - 21.0f * ( ( rand() >> 3 ) % 101 ) / 100.0f;
                        sceVu0ScaleVector( p->velocity, p->dirc, p->speed );
                        p->fadeInD = 1024;
                        p->fadeOutD = 113;
                        p->gene = &hitPhotonDummyG;
                    }
                }
            }
            else
            {
                endFlag = 1;
            }
            break;
        }
    case -24:
        {
            int a;
            int b;

            a = (int)temp[2].f;
            temp[2].f += temp[1].f;
            b = (int)temp[2].f - a;
            if ( b > 0 )
            {
                if ( ccCheckTarget( targetPtr ) && ccCheckTarget( (ccChar *)temp[0].i ) )
                {
                    effDrain( targetPtr, (ccChar *)temp[0].i, param, b );
                }
                flags -= b;
            }
            if ( flags < 1 )
            {
                endFlag = 1;
            }
            break;
        }
    case -26:
        {
            int fadeInTime = 0;
            int fadeOutTime = 0;
            int startTime = 0;
            int animTime = 30;
            int countTime = 5;
            int damageTime = 80;
            ccParticleGenerator *gp;
            float op[4];

            if ( cnt == startTime )
            {
                effSBLockonMark( pos );
                ccSeOn3D( 0x66, pos );
            }
            if ( cnt == animTime )
            {
                temp[0].i = (int)effSBStackNum( pos );
                ccSeOn3D( 0x67, pos );
                effStackRangeRing( pos, flags + 1 );
            }
            if ( cnt > animTime && ( cnt - 31 ) % countTime == 4 )
            {
                ( (ccEffect *)temp[0].i )->texAnmPat++;
                flags++;
                if ( flags < 8 )
                {
                    ccSeOn3D( 0x67, pos );
                    effStackRangeRing( pos, flags + 1 );
                }
            }
            if ( cnt == damageTime )
            {
                effSkillBreakSE( pos, 0x10 );
                ccMenu->menuNoiz->SetNoizBs( 50 );
                if ( checkCameraShakeRange( pos ) )
                {
                    cameraShake( 2, 1, 50, 2 );
                }
                ccVu0ClearVector( op );
                op[0] = DEG2RAD( -16384 );
                effSmokeRock( pos, op, 55.0f, 2, 12, 0 );
                sceVu0CopyVector( op, pos );
                effHugeFlareRing( op, 1 );
                gp = new ccParticleGenerator( &particleGeneratorTbl[242], 0, 0, 0, 0 );
                sceVu0CopyVector( op, pos );
                op[2] += 20.0f;
                sceVu0CopyVector( gp->pos, op );
                startParticleGenerator( gp );
                gp = new ccParticleGenerator( &particleGeneratorTbl[243], 0, 0, 0, 0 );
                sceVu0CopyVector( gp->pos, pos );
                startParticleGenerator( gp );
            }
            break;
        }
    case 168:
        ccDrawEnv::active->shadowAlpha = 0x80;
        break;
    }
done:
    cnt++;
    if ( lifeTime != -1 )
    {
        if ( age++ > lifeTime )
        {
            endFlag = 1;
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
}
#endif

/*
================
ccEffect::FadeIn
================
*/
void ccEffect::FadeIn( int fadeInTime, int tt )
{
    int timeCnt;
    timeCnt = tt;
    if ( timeCnt < 0 )
    {
        timeCnt = cnt;
    }
    if ( timeCnt <= fadeInTime )
    {
        transparency = (float)timeCnt / (float)fadeInTime;
    }
    else
    {
        transparency = 1.0f;
    }
}

/*
================
ccEffect::FadeOut
================
*/
void ccEffect::FadeOut( int fadeOutTime, int tt )
{
    if ( cnt >= tt - fadeOutTime )
    {
        transparency = (float)( tt - cnt ) / (float)fadeOutTime;
        if ( transparency < 0.0f )
        {
            transparency = 0.0f;
        }
    }
    else
    {
        transparency = 1.0f;
    }
}

/*
================
ccEffect::FadeInOut
================
*/
void ccEffect::FadeInOut( int fadeInTime, int fadeOutTime, int life )
{
    if ( cnt <= fadeInTime )
    {
        transparency = (float)cnt / (float)fadeInTime;
    }
    else if ( cnt >= life - fadeOutTime )
    {
        transparency = (float)( life - cnt ) / (float)fadeOutTime;
        if ( transparency < 0.0f )
        {
            transparency = 0.0f;
        }
    }
    else
    {
        transparency = 1.0f;
    }
}

/*
================
ccEffect2::InitEffect
================
*/
void ccEffect2::InitEffect( int effectID )
{
    id = effectID;
    status = 1;
    lifeTime = -1;
    age = 0;
    cnt = 0;
    endFlag = 0;
    targetPtr = 0;
    effPtr = 0;
}

/*
================
ccEffect2::Main
================
*/
void ccEffect2::Main()
{
    if ( endFlag == 1 )
    {
        ccThunderBoltElement *bep;           // v0

        status = 0;
        switch ( id )
        {
        case 0:
        case 1:
            bep = (ccThunderBoltElement *)effPtr;
            if ( bep )
            {
                delete bep;
            }
            break;
        }
        effPtr = 0;
    }
    else
    {
        ccThunderBoltElement *bep;           // v0

        switch ( id )
        {
        case 0:
        case 1:
            bep = (ccThunderBoltElement *)effPtr;
            if ( bep->EndFlg == 0 )
            {
                bep->Draw();
            }
            else
            {
                endFlag = 1;
                delete bep;
                effPtr = 0;
            }
            break;
        }
        cnt++;
        if ( lifeTime != -1 )
        {
            if ( lifeTime < age++ )
            {
                endFlag = 1;
            }
        }
    }
}

/*
================
effHitMark
================
*/
ccEffect *effHitMark( float *pos )
{
    ccParticleHitMark( pos );
    return 0;
}

/*
================
effHitRing
================
*/
ccEffect *effHitRing( float *pos, float *rot )
{
    ccEffect *eff;
    eff = effc->NewEffect( 131 );
    if ( eff )
    {
        eff->lifeTime = 15;
        sceVu0CopyVector( eff->pos, pos );
        sceVu0CopyVector( eff->rot, rot );
        eff->zyxFlag = 0;
        ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
        ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( 191 ), (ccClutChunk *)ccParticleAdrs( 190 ) );
    }
    return eff;
}

/*
================
effHitPhoton
================
*/
#ifdef NON_MATCHING // 001cc550 effHitPhoton__FPfPf OPEN: 10 of 52 words, register/schedule: register names differ
ccEffect *effHitPhoton( float *pos, float *rot )
{
    ccEffect *eff;                           // v0

    eff = effc->NewEffect( -23 );
    if ( eff != 0 )
    {
        sceVu0CopyVector( eff->pos, pos );
        sceVu0CopyVector( eff->rot, rot );
    }
    return eff;
}
#endif

/*
================
effHitMarkStr
================
*/
#ifdef NON_MATCHING // 001cc620 effHitMarkStr__FPfPfP7ccLayer
ccEffect *effHitMarkStr( float *pos, float *rot, ccLayer *layerPtr )
{
    ccEffect *eff;                           // v0

    eff = effcStr->NewEffectStr( 0, layerPtr );
    if ( eff )
    {
        sceVu0CopyVector( eff->pos, pos );
        SetEffClut( (ccEff *)eff->effPtr, hitMarkStrClut );
    }
    eff = effcStr->NewEffectStr( 1, layerPtr );
    if ( eff )
    {
        eff->lifeTime = 15;
        sceVu0CopyVector( eff->pos, pos );
        sceVu0CopyVector( eff->rot, rot );
        eff->zyxFlag = 0;
        ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
        ( (ccClump *)eff->effPtr )->ChangeClut( hitRingStrClut2, hitRingStrClut1 );
    }
    eff = effcStr->NewEffectStr( -1, layerPtr );
    if ( eff )
    {
        sceVu0CopyVector( eff->pos, pos );
        sceVu0CopyVector( eff->rot, rot );
    }
    return eff;
}
#endif

/*
================
effAttributeGuard
================
*/
ccEffect *effAttributeGuard( ccChar *target, ccChar *attacker )
{
    float pos[4];
    float rot[4];
    float a[4];
    float b[4];
    float scale[4];
    float size;
    ccEffect *eff;

    if ( !ccCheckTarget( target ) )
    {
        return 0;
    }
    if ( !ccCheckTarget( attacker ) )
    {
        return 0;
    }
    eff = effc->NewEffect( 170 );
    if ( eff )
    {
        eff->targetPtr = target;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
        sceVu0CopyVector( pos, target->pos );
        pos[2] = pos[2] + 0.5f * target->base->height;
        ccVu0ZeroVector( rot );
        if ( target == attacker )
        {
            sceVu0CopyVector( b, target->dirc );
            rot[2] = b[2];
        }
        else
        {
            sceVu0CopyVector( a, target->pos );
            a[2] = 0.0f;
            sceVu0CopyVector( b, attacker->pos );
            b[2] = 0.0f;
            sceVu0SubVector( b, b, a );
            rot[2] = DEG2RAD( RAD2DEG( atan2f( b[1], b[0] ) ) + 16384 );
        }
        sceVu0CopyVector( eff->pos, pos );
        sceVu0CopyVector( eff->rot, rot );
        switch ( ccCheckObjectSize( target ) )
        {
        case 4:
            size = 1.0f;
            break;
        case 3:
            size = 2.0f;
            break;
        case 1:
            size = 3.5f;
            break;
        }
        sceVu0ScaleVector( scale, oneVector, size );
        sceVu0CopyVector( eff->scale, scale );
        sceVu0CopyVector( pos, target->pos );
        ccSeOn3D( 99, pos );
    }
    return eff;
}

/*
================
effAttributeCritical
================
*/
ccEffect *effAttributeCritical( ccChar *target )
{
    float pos[4];
    int col1;
    ccEffect *eff;

    eff = effc->NewEffect( 169 );
    if ( eff )
    {
        eff->targetPtr = target;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
        ccVu0ZeroVector( pos );
        pos[2] = 0.5f * target->base->height;
        sceVu0CopyVector( eff->offset, pos );
        eff->lifeTime = 50;
        eff->velocity = 10.0f;
        eff->temp[0].i = 0;
        switch ( target->CheckCharAttribute( 1 ) )
        {
        case 2:
            col1 = 237;
            break;
        case 3:
            col1 = 238;
            break;
        case 4:
            col1 = 239;
            break;
        case 5:
            col1 = 240;
            break;
        case 6:
            col1 = 241;
            break;
        case 7:
            col1 = 242;
            break;
        default:
            col1 = 237;
            break;
        }
        ( (ccEff *)eff->effPtr )->tex.clutChunk = (ccClutChunk *)ccParticleAdrs( col1 );
        ( (ccEff *)eff->effPtr )->SetRenderState( (CC_RENDER_STATE_TYPE)0, 0 );
        eff->layer = effSBL;
    }
    return eff;
}

/*
================
effHealSkill
================
*/
ccEffect *effHealSkill( ccChar *target, int id )
{
    int level;

    level = id - 149;
    return effHeal( target, level );
}

/*
================
effHeal
================
*/
ccEffect *effHeal( ccChar *target, int level )
{
    float p[4];
    ccEffect *eff;

    eff = effc->NewEffect( 130 );
    if ( eff )
    {
        eff->lifeTime = 30;
        eff->posPtr = &target->pos;
    }
    eff = effc->NewEffect( -19 );
    if ( eff )
    {
        eff->lifeTime = 30;
        eff->level = level;
        eff->posPtr = &target->pos;
        ccParticleHeal( target, 1 );
        sceVu0CopyVector( p, target->pos );
        ccSeOn3D( 75, p );
    }
    return 0;
}

/*
================
effFlareRing
================
*/
#ifdef NON_MATCHING // 001ccec0 effFlareRing__FPfi MATCH-PENDING: R17, byte-exact only with a dead store of eff before the helper (retail zeroes the result register ahead of the effc load)
ccEffect *effFlareRing( float *pos, int col )
{
    ccEffect *eff;
    int clt;

    eff = 0;
    eff = effc->NewEffect( 7 );
    if ( eff )
    {
        eff->lifeTime = 15;
        sceVu0CopyVector( eff->pos, pos );
        if ( col > 0 && col < 7 )
        {
            ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
            switch ( col )
            {
            case 1:
                clt = 191;
                break;
            case 2:
                clt = 192;
                break;
            case 3:
                clt = 193;
                break;
            case 4:
                clt = 194;
                break;
            case 5:
                clt = 195;
                break;
            case 6:
                clt = 196;
                break;
            }
            ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( clt ), (ccClutChunk *)ccParticleAdrs( 190 ) );
        }
    }
    return eff;
}
#endif

/*
================
effHugeFlareRing
================
*/
#ifdef NON_MATCHING // 001cd050 effHugeFlareRing__FPfi MATCH-PENDING: R17, byte-exact only with a dead store of eff before the helper (retail zeroes the result register ahead of the effc load)
ccEffect *effHugeFlareRing( float *pos, int col )
{
    ccEffect *eff;
    int clt;

    eff = 0;
    eff = effc->NewEffect( 171 );
    if ( eff )
    {
        eff->lifeTime = 20;
        sceVu0CopyVector( eff->pos, pos );
        if ( col > 0 && col < 7 )
        {
            ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
            switch ( col )
            {
            case 1:
                clt = 191;
                break;
            case 2:
                clt = 192;
                break;
            case 3:
                clt = 193;
                break;
            case 4:
                clt = 194;
                break;
            case 5:
                clt = 195;
                break;
            case 6:
                clt = 196;
                break;
            }
            ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( clt ), (ccClutChunk *)ccParticleAdrs( 190 ) );
        }
    }
    return eff;
}
#endif

/*
================
effStackRangeRing
================
*/
#ifdef NON_MATCHING // 001cd1e0 effStackRangeRing__FPfi MATCH-PENDING: R17, byte-exact only with a dead store of eff before the helper (retail zeroes the result register ahead of the effc load)
ccEffect *effStackRangeRing( float *pos, int range )
{
    int life;
    ccEffect *eff;

    eff = 0;
    life = 9;
    eff = effc->NewEffect( 172 );
    if ( eff )
    {
        sceVu0CopyVector( eff->pos, pos );
        eff->temp[0].f = 1.0f;
        eff->temp[1].i = 0;
        eff->param = range;
        switch ( range )
        {
        case 1:
            eff->temp[0].f = 1.0f;
            break;
        case 2:
            eff->temp[0].f = 1.5f;
            break;
        case 3:
            eff->temp[0].f = 2.0f;
            break;
        case 4:
            eff->temp[0].f = 2.5f;
            break;
        case 5:
            eff->temp[0].f = 3.0f;
            break;
        case 6:
            eff->temp[0].f = 3.5f;
            break;
        case 7:
            eff->temp[0].f = 4.0f;
            break;
        case 8:
            eff->temp[0].f = 4.5f;
            life += 11;
            break;
        }
        eff->lifeTime = (float)life;
    }
    return eff;
}
#endif

/*
================
effAfterDrain
================
*/
ccEffect *effAfterDrain( ccChar *target, int size )
{
    int t;
    ccEffect *eff;

    if ( size == -1 )
    {
        switch ( ccCheckObjectSize( target ) )
        {
        case 4:
            size = 0;
            break;
        case 3:
            size = 1;
            break;
        case 1:
            size = 2;
            break;
        }
    }
    switch ( size )
    {
    case 0:
    case 1:
    case 2:
        t = size + 12;
        break;
    }
    eff = effc->NewEffect( t );
    if ( eff )
    {
        sceVu0CopyVector( eff->pos, target->pos );
        eff->targetPtr = target;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
    }
    return eff;
}

/*
================
effMeteoFireBall2
================
*/
#ifdef NON_MATCHING // 001cd4e0 effMeteoFireBall2__FPfP6ccChari OPEN: 16 of 337 words, register/schedule: p, t, atr land in s5, s6, s4 (retail s4, s5, s6)
ccEffect *effMeteoFireBall2( float *p, ccChar *t, int atr )
{
    ccParticleGenerator *gp;
    ccEffect *eff1;
    ccEffect *eff2;
    float r[4];
    float pp[4];
    float hit;
    float z0;
    int i;
    int p1;
    int p2;
    int p3;
    int rn;

    p3 = p2 = p1 = -1;
    short et[4][3] = { { 185, 186, 187 }, { 87, 88, 89 }, { -1, -1, -1 }, { 188, -1, -1 } };
    switch ( atr )
    {
    case 4:
        p1 = 87;
        p3 = 0;
        break;
    case 16:
        p1 = 6;
        p2 = 5;
        p3 = 1;
        break;
    case 64:
        p1 = -14;
        p3 = 2;
        break;
    case 128:
        p1 = 88;
        p3 = 3;
        break;
    }
    ccASSERT( ccCheckTarget( t ) != 0 );
    eff1 = effc->NewEffect( p1 );
    if ( eff1 )
    {
        eff1->lifeTime = 300;
        eff1->param = atr;
        sceVu0CopyVector( eff1->offset, p );
        eff1->targetPtr = t;
        sceVu0CopyVector( eff1->posT, eff1->targetPtr->pos );
        switch ( p3 )
        {
        case 1:
            ccVu0ClearVector( r );
            r[0] = DEG2RAD( 16384 );
            sceVu0CopyVector( eff1->rot, r );
            break;
        case 3:
            ccVu0ClearVector( r );
            r[0] = DEG2RAD( 8192 );
            sceVu0CopyVector( eff1->rot, r );
            sceVu0ScaleVector( eff1->scale, oneVector, 4.0f );
            ( (ccClump *)eff1->effPtr )->SetFogSw( 1 );
            break;
        default:
            ccVu0ClearVector( r );
            rn = rand() >> 3;
            r[0] = DEG2RAD( rn & 0x7000 );
            r[1] = DEG2RAD( ( rn << 4 ) & 0x7000 );
            r[2] = DEG2RAD( ( rn << 8 ) & 0xf000 );
            sceVu0CopyVector( eff1->rot, r );
            if ( p3 == 0 )
            {
                ( (ccClump *)eff1->effPtr )->SetFogSw( 1 );
            }
            break;
        }
        eff1->speed[2] = -20.0f;
        sceVu0CopyVector( r, t->pos );
        sceVu0AddVector( r, r, p );
        r[2] = p[2];
        sceVu0CopyVector( eff1->pos, r );
        eff1->flags = 1;
        if ( p2 > 0 )
        {
            eff2 = effc->NewEffect( p2 );
            if ( eff2 )
            {
                eff2->lifeTime = 300;
                eff2->linkPtr = eff1;
            }
        }
        sceVu0CopyVector( pp, t->pos );
        z0 = pp[2];
        sceVu0AddVector( pp, pp, p );
        pp[3] = 1.0f;
        {
            hit = ccLandHitCheck2( pp, -1.0f * ( 500.0f + pp[2] ), 0x20000000 );
            if ( hit == 9900.0f )
            {
                eff1->temp[0].f = z0;
            }
            else
            {
                eff1->temp[0].f = hit;
            }
        }
        for ( i = 0; i < 3; i++ )
        {
            if ( et[p3][i] > 0 )
            {
                gp = new ccParticleGenerator( &particleGeneratorTbl[et[p3][i]], 0, 0, 0, 0 );
                gp->SyncPos( eff1->pos );
                gp->syncSW = &eff1->flags;
                startParticleGenerator( gp );
            }
        }
    }
    return eff1;
}
#endif

/*
================
effSmokeRock
================
*/
ccEffect *effSmokeRock( float *p, float *r, float v, int, int n, int c )
{
    ccParticleGenerator *gp;
    ccEffect *eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    int ts;
    int tf;

    for ( i = 0; i < n; i++ )
    {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD( ( rn << 8 ) & 0xfc00 );
        a[2] = DEG2RAD( ( rn & 0xf00 ) + 4096 );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, a );
        ccVu0ClearVector( a );
        a[1] = -1.0f;
        sceVu0ApplyMatrix( a, m, a );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, r );
        sceVu0ApplyMatrix( a, m, a );
        eff = effc->NewEffect( ( rn & 15 ) % 3 + 9 );
        if ( eff )
        {
            eff->lifeTime = 90;
            sceVu0CopyVector( eff->pos, p );
            sceVu0ScaleVector( eff->speed, a, v * ( ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f ) );
            eff->velocity = v;
            eff->rotSpeed[0] = ( rn >> 4 ) & 0xf000;
            eff->rotSpeed[2] = ( rn >> 8 ) & 0xf000;
            tf = -1;
            switch ( c )
            {
            case 0:
                ts = 189;
                break;
            case -1:
            default:
                ts = 85;
                tf = 86;
                break;
            }
            ( (ccClump *)eff->effPtr )->SetFogSw( 1 );
            gp = new ccParticleGenerator( &particleGeneratorTbl[ts], 0, 0, 0, 0 );
            gp->SyncPos( eff->pos );
            startParticleGenerator( gp );
            if ( tf > 0 )
            {
                gp = new ccParticleGenerator( &particleGeneratorTbl[tf], 0, 0, 0, 0 );
                gp->SyncPos( eff->pos );
                startParticleGenerator( gp );
            }
        }
    }
    return eff;
}

/*
================
effLevelUp
================
*/
#ifdef NON_MATCHING // 001cdde0 effLevelUp__FP6ccChar MATCH-PENDING: R17, byte-exact only with a dead store of eff before the helper (retail zeroes the result register ahead of the effc load)
ccEffect *effLevelUp( ccChar *t )
{
    ccEffect *eff;

    eff = 0;
    eff = effc->NewEffect( 2 );
    if ( eff )
    {
        eff->targetPtr = t;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
        eff->lifeTime = 80;
        eff->velocity = 10.0f;
        eff->temp[0].i = 0;
        eff->temp[1].f = 20.0f + t->base->height;
        ( (ccEff *)eff->effPtr )->SetRenderState( (CC_RENDER_STATE_TYPE)0, 0 );
        eff->layer = effSBL;
    }
    return eff;
}
#endif

/*
================
effTransferRing
================
*/
ccEffect *effTransferRing( ccChar *t, float offZ )
{
    float p[4];
    ccEffect *eff;

    eff = effc->NewEffect( 3 );
    if ( eff )
    {
        eff->lifeTime = 40;
        ccVu0ClearVector( p );
        sceVu0CopyVector( eff->scale, p );
        p[2] = offZ;
        sceVu0CopyVector( eff->offset, p );
        p[2] = DEG2RAD( rand() & 0x3f00 );
        sceVu0CopyVector( eff->rot, p );
        eff->targetPtr = t;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
    }
    return eff;
}

/*
================
effTransfer
================
*/
#ifdef NON_MATCHING // 001ce020 effTransfer__FP6ccChar MATCH-PENDING: R17, byte-exact only with a dead store of eff before the helper (retail zeroes the result register ahead of the effc load)
ccEffect *effTransfer( ccChar *t )
{
    float p[4];
    ccEffect *eff;

    eff = 0;
    eff = effc->NewEffect( 4 );
    if ( eff )
    {
        eff->targetPtr = t;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
        eff->lifeTime = 12;
        eff->temp[0].f = 20.0f + t->base->height;
        sceVu0CopyVector( p, t->pos );
        ccSeOn3D( 76, p );
    }
    return eff;
}
#endif

/*
================
effWarpTransfer
================
*/
#ifdef NON_MATCHING // 001ce120 effWarpTransfer__FP6ccChar MATCH-PENDING: R17, byte-exact only with a dead store of eff before the helper (retail zeroes the result register ahead of the effc load)
ccEffect *effWarpTransfer( ccChar *t )
{
    float p[4];
    ccEffect *eff;

    eff = 0;
    eff = effc->NewEffect( -25 );
    if ( eff )
    {
        eff->targetPtr = t;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
        eff->lifeTime = 2;
        eff->temp[0].f = 20.0f + t->base->height;
        sceVu0CopyVector( p, t->pos );
        ccSeOn3D( 76, p );
    }
    return eff;
}
#endif

/*
================
effTransferStr
================
*/
ccEffect *effTransferStr( float *pos, float offZ, ccLayer *layerPtr )
{
    ccEffect *eff;

    eff = effcStr->NewEffectStr( -2, layerPtr );
    if ( eff )
    {
        eff->lifeTime = 50;
        sceVu0CopyVector( eff->pos, pos );
        eff->offset[2] = offZ;
    }
    return eff;
}

/*
================
effSmoke
================
*/
int effSmoke( float *pos, float *speed, float scale, int life, int id, unsigned short f_in, unsigned short f_out )
{
    int rn;
    ccParticle *pp;

    rn = rand() >> 3;
    pp = ccParticleSetup( id, pos, (int)( life - 0.5f * life * ( rn % 101 ) / 100.0f ), 0, &ccpgSmoke );
    if ( pp )
    {
        sceVu0CopyVector( pp->velocity, speed );
        pp->speed = (float)fabs( sqrtf( sceVu0InnerProduct( pp->velocity, pp->velocity ) ) );
        pp->size = scale;
        pp->scale[1] = scale;
        pp->scale[0] = scale;
        pp->fadeInD = f_in;
        pp->fadeOutD = f_out;
        pp->rotate[3] = ( rn >> 3 ) & 0xfff0;
        return 1;
    }
    return 0;
}

/*
================
effSmokeN
================
*/
int effSmokeN( float *pos, float *speed, float scale, int life, int id, unsigned short f_in, unsigned short f_out )
{
    ccParticle *pp;
    int rn;

    rn = rand() >> 3;
    pp = ccParticleSetup( id, pos, (int)( life - 0.5f * life * ( rn % 101 ) / 100.0f ), 0, &ccpgSmoke );
    if ( pp )
    {
        pp->distSW = 0;
        sceVu0CopyVector( pp->velocity, speed );
        pp->speed = (float)fabs( sqrtf( sceVu0InnerProduct( pp->velocity, pp->velocity ) ) );
        pp->size = scale;
        pp->scale[1] = scale;
        pp->scale[0] = scale;
        pp->fadeInD = f_in;
        pp->fadeOutD = f_out;
        pp->rotate[3] = ( rn >> 3 ) & 0xfff0;
        return 1;
    }
    return 0;
}

/*
================
ccEffPawSmoke
================
*/
int ccEffPawSmoke( ccChar *tp, float speed )
{
    int c;
    int ha;
    ccObj *op;
    float lp[4];
    float rp[4];
    float p[4];
    float s[4];
    float m[4][4];

    sceVu0CopyVector( p, tp->dirc );
    sceVu0UnitMatrix( m );
    sceVu0RotMatrixZ( m, m, p[2] );
    op = (ccObj *)tp->clump->GetObjAdrsF( "OBJ_t0 l foot", 0, 0 );
    sceVu0CopyVector( lp, GetWorldPosPtr( op ) );
    lp[3] = 1.0f;
    op = (ccObj *)tp->clump->GetObjAdrsF( "OBJ_t0 r foot", 0, 0 );
    sceVu0CopyVector( rp, GetWorldPosPtr( op ) );
    rp[3] = 1.0f;
    if ( lp[2] < rp[2] )
    {
        sceVu0CopyVector( p, lp );
    }
    else
    {
        sceVu0CopyVector( p, rp );
    }
    ccLandHitCheck( p, 0x20000000 );
    ha = checkHitResultAttlibute() & 0xf0f0f0;
    switch ( ha )
    {
    case 0x606060:
    case 0x505050:
    case 0x404040:
    case 0xe0e0e0:
    case 0xd0d0d0:
    case 0xc0c0c0:
    case 0x90b0c0:
    case 0x7090a0:
    case 0x507080:
    case 0x405060:
    case 0x304050:
        c = 4;
        break;
    case 0x8080f0:
    case 0x70c0e0:
    case 0x60b0d0:
    case 0xc0d000:
    case 0xb0c000:
        return 0;
    default:
        c = 133;
        break;
    }
    ccVu0ClearVector( s );
    s[1] = 0.1f * ( 0.0375f * ( -1.0f * speed ) * (float)( 10 - rand() % 5 ) );
    sceVu0ApplyMatrix( s, m, s );
    return effSmokeGen( p, s, 1.5f, 10, c, 1024, 64, &ccpgPawSmoke );
}

/*
================
effIceRock
================
*/
ccEffect *effIceRock( float *p, float *r, float v, float s, int n )
{
    ccEffect *eff;
    float a[4];
    float scale[4];
    float m[4][4];
    int rn;
    int i;

    scale[0] = scale[1] = scale[2] = s;
    scale[3] = 1.0f;
    for ( i = 0; i < n; i++ )
    {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD( ( rn << 8 ) & 0xfc00 );
        a[2] = DEG2RAD( ( rn & 0xf00 ) + 4096 );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, a );
        ccVu0ClearVector( a );
        a[1] = -1.0f;
        sceVu0ApplyMatrix( a, m, a );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, r );
        sceVu0ApplyMatrix( a, m, a );
        eff = effc->NewEffect( rn % 4 + 15 );
        if ( eff )
        {
            eff->lifeTime = 90;
            sceVu0CopyVector( eff->pos, p );
            sceVu0CopyVector( eff->scale, scale );
            sceVu0ScaleVector( eff->speed, a, v * ( ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f ) );
            eff->speed[2] *= 0.6f;
            eff->velocity = v;
            eff->rotSpeed[0] = ( rn >> 4 ) & 0xf00;
            eff->rotSpeed[2] = ( rn >> 8 ) & 0xf00;
            ( (ccClump *)eff->effPtr )->SetFogSw( 1 );
        }
    }
    return eff;
}

/*
================
effOpenBox
================
*/
int effOpenBox( float *pos )
{
    ccParticleGenerator *gp;

    gp = new ccParticleGenerator( &particleGeneratorTbl[94], 0, 0, 0, 0 );
    sceVu0CopyVector( gp->pos, pos );
    startParticleGenerator( gp );
    return 1;
}

/*
================
effResurrect
================
*/
ccEffect *effResurrect( ccChar *tp )
{
    float pos[4];
    ccParticleGenerator *gp;
    ccEffect *eff;

    eff = effc->NewEffect( -1 );
    if ( eff )
    {
        eff->lifeTime = 120;
        eff->targetPtr = tp;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
        eff->temp[0].f = 0.5f * tp->base->height;
        gp = new ccParticleGenerator( &particleGeneratorTbl[61], 0, 0, 0, 0 );
        ccVu0ZeroVector( pos );
        pos[2] = 100.0f + tp->base->height;
        sceVu0CopyVector( gp->offset, pos );
        gp->SyncPos( CharPosPtr( tp ) );
        startParticleGenerator( gp );
    }
    return eff;
}

/*
================
effCure
================
*/
ccEffect *effCure( ccChar *tp )
{
    float pos[4];
    ccParticleGenerator *gp;
    ccEffect *eff;

    eff = effc->NewEffect( -2 );
    if ( eff )
    {
        eff->lifeTime = 120;
        eff->targetPtr = tp;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
        eff->temp[0].f = 0.5f * tp->base->height;
        gp = new ccParticleGenerator( &particleGeneratorTbl[107], 0, 0, 0, 0 );
        ccVu0ZeroVector( pos );
        pos[2] = 100.0f + tp->base->height;
        sceVu0CopyVector( gp->offset, pos );
        gp->SyncPos( CharPosPtr( tp ) );
        startParticleGenerator( gp );
    }
    return eff;
}

/*
================
effSanity
================
*/
ccEffect *effSanity( ccChar *tp )
{
    float pos[4];
    ccParticleGenerator *gp;
    ccEffect *eff;

    eff = effc->NewEffect( -3 );
    if ( eff )
    {
        eff->lifeTime = 120;
        eff->targetPtr = tp;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
        eff->temp[0].f = 0.5f * tp->base->height;
        gp = new ccParticleGenerator( &particleGeneratorTbl[108], 0, 0, 0, 0 );
        ccVu0ZeroVector( pos );
        pos[2] = 100.0f + tp->base->height;
        sceVu0CopyVector( gp->offset, pos );
        gp->SyncPos( CharPosPtr( tp ) );
        startParticleGenerator( gp );
    }
    return eff;
}

/*
================
effProtect
================
*/
ccEffect *effProtect( ccChar *target, int sw, int size )
{
    int t;
    ccEffect *eff;

    if ( size == -1 )
    {
        switch ( ccCheckObjectSize( target ) )
        {
        case 4:
            size = 0;
            break;
        case 3:
            size = 1;
            break;
        case 1:
            size = 2;
            break;
        }
    }
    if ( sw )
    {
        switch ( size )
        {
        case 0:
        case 1:
        case 2:
            t = size + 22;
            break;
        }
    }
    else
    {
        switch ( size )
        {
        case 0:
        case 1:
        case 2:
            t = size + 19;
            break;
        }
    }
    eff = effc->NewEffect( t );
    if ( eff )
    {
        sceVu0CopyVector( eff->pos, target->pos );
        eff->targetPtr = target;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
        eff->posPtr = &target->pos;
        if ( sw )
        {
            ccSeOn3D( 80, eff->pos );
        }
    }
    return eff;
}

/*
================
effVirusCrystal
================
*/
#ifdef NON_MATCHING // 001cf420 effVirusCrystal__FPf OPEN: 9 of 71 words, register/schedule: pos and eff land in s1 and s0 (retail s0 and s1)
ccEffect *effVirusCrystal( float *pos )
{
    ccEffect *eff;
    ccParticleGenerator *gp;

    eff = effc->NewEffect( -4 );
    if ( eff )
    {
        eff->lifeTime = 60;
        sceVu0CopyVector( eff->pos, pos );
        gp = new ccParticleGenerator( &particleGeneratorTbl[109], 0, 0, 0, 0 );
        sceVu0CopyVector( gp->pos, pos );
        startParticleGenerator( gp );
    }
    return eff;
}
#endif

/*
================
effWoodFragment
================
*/
#ifdef NON_MATCHING // 001cf540 effWoodFragment__FPfPfffii OPEN: 6 of 217 words, register/schedule: d, n and c land in s3, s5, s6 (retail s5, s6, s3)
ccEffect *effWoodFragment( float *p, float *d, float v, float r, int n, int c )
{
    ccEffect *eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    float x;

    for ( i = 0; i < n; i++ )
    {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD( ( rn << 8 ) & 0xfc00 );
        a[2] = DEG2RAD( rn % 12288 + 4096 );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, a );
        ccVu0ClearVector( a );
        a[1] = -1.0f;
        sceVu0ApplyMatrix( a, m, a );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, d );
        sceVu0ApplyMatrix( a, m, a );
        eff = effc->NewEffect( ( rn & 15 ) % 3 + 25 );
        if ( eff )
        {
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->speed, a, v * x );
            eff->velocity = v;
            eff->rotSpeed[0] = ( rn >> 4 ) & 0x3c00;
            eff->rotSpeed[2] = ( rn >> 8 ) & 0x3c00;
            eff->rot[0] += DEG2RAD( eff->rotSpeed[0] * 3 );
            eff->rot[2] += DEG2RAD( eff->rotSpeed[2] * 3 );
            sceVu0Normalize( a, eff->speed );
            x = ( 100.0f - (float)( ( rn >> 16 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( a, a, r * x );
            sceVu0AddVector( a, a, p );
            eff->lifeTime = 90;
            sceVu0CopyVector( eff->pos, a );
            if ( c )
            {
                ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
                ( (ccClump *)eff->effPtr )->ChangeClut( WoodClt2, WoodClt1 );
            }
        }
    }
    return eff;
}
#endif

/*
================
effEggshellFragment
================
*/
#ifdef NON_MATCHING // 001cf8b0 effEggshellFragment__FPfPfffii OPEN: 6 of 217 words, register/schedule: d, n and c land in s3, s5, s6 (retail s5, s6, s3)
ccEffect *effEggshellFragment( float *p, float *d, float v, float r, int n, int c )
{
    ccEffect *eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    float x;

    for ( i = 0; i < n; i++ )
    {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD( ( rn << 8 ) & 0xfc00 );
        a[2] = DEG2RAD( rn % 12288 + 4096 );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, a );
        ccVu0ClearVector( a );
        a[1] = -1.0f;
        sceVu0ApplyMatrix( a, m, a );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, d );
        sceVu0ApplyMatrix( a, m, a );
        eff = effc->NewEffect( ( rn & 15 ) % 3 + 138 );
        if ( eff )
        {
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->speed, a, v * x );
            eff->velocity = v;
            eff->rotSpeed[0] = ( rn >> 4 ) & 0x3c00;
            eff->rotSpeed[2] = ( rn >> 8 ) & 0x3c00;
            eff->rot[0] += DEG2RAD( eff->rotSpeed[0] * 3 );
            eff->rot[2] += DEG2RAD( eff->rotSpeed[2] * 3 );
            sceVu0Normalize( a, eff->speed );
            x = ( 100.0f - (float)( ( rn >> 16 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( a, a, r * x );
            sceVu0AddVector( a, a, p );
            eff->lifeTime = 90;
            sceVu0CopyVector( eff->pos, a );
            if ( c )
            {
                ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
                ( (ccClump *)eff->effPtr )->ChangeClut( WoodClt2, WoodClt1 );
            }
        }
    }
    return eff;
}
#endif

/*
================
effPotFragment
================
*/
#ifdef NON_MATCHING // 001cfc20 effPotFragment__FPfPfffii OPEN: 6 of 217 words, register/schedule: d, n and c land in s3, s5, s6 (retail s5, s6, s3)
ccEffect *effPotFragment( float *p, float *d, float v, float r, int n, int c )
{
    ccEffect *eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    float x;

    for ( i = 0; i < n; i++ )
    {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD( ( rn << 8 ) & 0xfc00 );
        a[2] = DEG2RAD( rn % 12288 + 4096 );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, a );
        ccVu0ClearVector( a );
        a[1] = -1.0f;
        sceVu0ApplyMatrix( a, m, a );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, d );
        sceVu0ApplyMatrix( a, m, a );
        eff = effc->NewEffect( ( rn & 15 ) % 3 + 142 );
        if ( eff )
        {
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->speed, a, v * x );
            eff->velocity = v;
            eff->rotSpeed[0] = ( rn >> 4 ) & 0x3c00;
            eff->rotSpeed[2] = ( rn >> 8 ) & 0x3c00;
            eff->rot[0] += DEG2RAD( eff->rotSpeed[0] * 3 );
            eff->rot[2] += DEG2RAD( eff->rotSpeed[2] * 3 );
            sceVu0Normalize( a, eff->speed );
            x = ( 100.0f - (float)( ( rn >> 16 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( a, a, r * x );
            sceVu0AddVector( a, a, p );
            eff->lifeTime = 90;
            sceVu0CopyVector( eff->pos, a );
            if ( c )
            {
                ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
                ( (ccClump *)eff->effPtr )->ChangeClut( WoodClt2, WoodClt1 );
            }
        }
    }
    return eff;
}
#endif

/*
================
effBoneFragment
================
*/
#ifdef NON_MATCHING // 001cff90 effBoneFragment__FPfPfffii OPEN: 6 of 217 words, register/schedule: d, n and c land in s3, s5, s6 (retail s5, s6, s3)
ccEffect *effBoneFragment( float *p, float *d, float v, float r, int n, int c )
{
    ccEffect *eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    float x;

    for ( i = 0; i < n; i++ )
    {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD( ( rn << 8 ) & 0xfc00 );
        a[2] = DEG2RAD( rn % 12288 + 4096 );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, a );
        ccVu0ClearVector( a );
        a[1] = -1.0f;
        sceVu0ApplyMatrix( a, m, a );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, d );
        sceVu0ApplyMatrix( a, m, a );
        eff = effc->NewEffect( ( rn & 15 ) % 3 + 146 );
        if ( eff )
        {
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->speed, a, v * x );
            eff->velocity = v;
            eff->rotSpeed[0] = ( rn >> 4 ) & 0x3c00;
            eff->rotSpeed[2] = ( rn >> 8 ) & 0x3c00;
            eff->rot[0] += DEG2RAD( eff->rotSpeed[0] * 3 );
            eff->rot[2] += DEG2RAD( eff->rotSpeed[2] * 3 );
            sceVu0Normalize( a, eff->speed );
            x = ( 100.0f - (float)( ( rn >> 16 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( a, a, r * x );
            sceVu0AddVector( a, a, p );
            eff->lifeTime = 90;
            sceVu0CopyVector( eff->pos, a );
            if ( c )
            {
                ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
                ( (ccClump *)eff->effPtr )->ChangeClut( WoodClt2, WoodClt1 );
            }
        }
    }
    return eff;
}
#endif

/*
================
effCrushBarrel
================
*/
int effCrushBarrel( float *p, int c )
{
    float pp[4];
    float tt[4];
    int n = 15;
    float r = 50.0f;
    float v = 18.0f;

    sceVu0CopyVector( pp, p );
    pp[2] += r;
    ccVu0ZeroVector( tt );
    tt[0] = DEG2RAD( -16384 );
    effWoodFragment( p, tt, v, r, n, c );
    effCrushDust( p, 110 );
    return 1;
}

/*
================
effCrushEgg
================
*/
int effCrushEgg( float *p, int c )
{
    float pp[4];
    float tt[4];
    int n = 15;
    float r = 50.0f;
    float v = 18.0f;

    sceVu0CopyVector( pp, p );
    pp[2] += r;
    ccVu0ZeroVector( tt );
    tt[0] = DEG2RAD( -16384 );
    effEggshellFragment( p, tt, v, r, n, c );
    effCrushDust( p, 110 );
    return 1;
}

/*
================
effCrushPot
================
*/
int effCrushPot( float *p, int c )
{
    float pp[4];
    float tt[4];
    int n = 15;
    float r = 50.0f;
    float v = 18.0f;

    sceVu0CopyVector( pp, p );
    pp[2] += r;
    ccVu0ZeroVector( tt );
    tt[0] = DEG2RAD( -16384 );
    effPotFragment( p, tt, v, r, n, c );
    effCrushDust( p, 110 );
    return 1;
}

/*
================
effCrushCorpse
================
*/
int effCrushCorpse( float *p, int c )
{
    float pp[4];
    float tt[4];
    int n = 15;
    float r = 50.0f;
    float v = 18.0f;

    sceVu0CopyVector( pp, p );
    pp[2] += r;
    ccVu0ZeroVector( tt );
    tt[0] = DEG2RAD( -16384 );
    effBoneFragment( p, tt, v, r, n, c );
    effCrushDust( p, 110 );
    return 1;
}

/*
================
effOpenTrapBox
================
*/
ccEffect *effOpenTrapBox( float *p, int bc, int sc )
{
    float pp[4];
    float tt[4];
    ccEffect *eff;
    int m;
    int n = 15;
    float r = 50.0f;
    float v = 18.0f;

    eff = effc->NewEffect( -5 );
    if ( eff )
    {
        eff->lifeTime = 5;
        sceVu0CopyVector( eff->pos, p );
        m = ( sc == 0 ) ? 1 : 0;
        eff->param = m;
        sceVu0CopyVector( pp, p );
        pp[2] += r;
        if ( bc )
        {
            ccVu0ZeroVector( tt );
            tt[0] = DEG2RAD( -16384 );
            effWoodFragment( p, tt, v, r, n, bc );
        }
        effCrushDust( p, sc + 110 );
        ccSeOn3D( 39, p );
    }
    return eff;
}

/*
================
effRemoveTrap
================
*/
ccEffect *effRemoveTrap( float *p, int t1, int t2 )
{
    ccParticleGenerator *gp;
    ccEffect *eff;
    int tx1 = 101;
    int tx2 = 118;

    if ( t1 != -1 )
    {
        tx1 = t1;
    }
    if ( t2 != -1 )
    {
        tx2 = t2;
    }
    eff = effc->NewEffect( -6 );
    if ( eff )
    {
        eff->lifeTime = 5;
        sceVu0CopyVector( eff->pos, p );
        eff->param = tx2;
        gp = new ccParticleGenerator( &particleGeneratorTbl[118], 0, 0, 0, 0 );
        sceVu0CopyVector( gp->pos, p );
        gp->pTexMod = tx1;
        startParticleGenerator( gp );
    }
    return eff;
}

/*
================
effFountain
================
*/
int effFountain( float *p, int *sw )
{
    ccParticleGenerator *gp;

    gp = new ccParticleGenerator( &particleGeneratorTbl[120], 0, 0, 0, 0 );
    sceVu0CopyVector( gp->pos, p );
    gp->syncSW = sw;
    startParticleGenerator( gp );
    gp = new ccParticleGenerator( &particleGeneratorTbl[121], 0, 0, 0, 0 );
    sceVu0CopyVector( gp->pos, p );
    gp->syncSW = sw;
    startParticleGenerator( gp );
    return 1;
}

/*
================
effBossRoomEntrance
================
*/
int effBossRoomEntrance( float *p, int *sw )
{
    ccParticleGenerator *gp;

    gp = new ccParticleGenerator( &particleGeneratorTbl[122], 0, 0, 0, 0 );
    if ( gp )
    {
        sceVu0CopyVector( gp->pos, p );
        gp->syncSW = sw;
        startParticleGenerator( gp );
    }
    return 1;
}

/*
================
effDungeonEntrance
================
*/
int effDungeonEntrance( float *p, int *sw, int col )
{
    int tx;
    ccParticleGenerator *gp;

    gp = new ccParticleGenerator( &particleGeneratorTbl[238], 0, 0, 0, 0 );
    if ( gp )
    {
        sceVu0CopyVector( gp->pos, p );
        gp->syncSW = sw;
        tx = effDungeonEntranceColor[col];
        if ( tx != -1 )
        {
            gp->pTexMod = tx;
        }
        startParticleGenerator( gp );
    }
    return 1;
}

/*
================
effUseSymbol
================
*/
int effUseSymbol( float *p )
{
    ccParticleGenerator *gp;

    gp = new ccParticleGenerator( &particleGeneratorTbl[123], 0, 0, 0, 0 );
    sceVu0CopyVector( gp->pos, p );
    startParticleGenerator( gp );
    gp = new ccParticleGenerator( &particleGeneratorTbl[124], 0, 0, 0, 0 );
    sceVu0CopyVector( gp->pos, p );
    startParticleGenerator( gp );
    return 1;
}

/*
================
effStatueOfGod
================
*/
int effStatueOfGod( float *p, int *sw )
{
    ccParticleGenerator *gp;

    gp = new ccParticleGenerator( &particleGeneratorTbl[125], 0, 0, 0, 0 );
    sceVu0CopyVector( gp->pos, p );
    gp->syncSW = sw;
    startParticleGenerator( gp );
    return 1;
}

/*
================
effEvolvePG
================
*/
#ifdef NON_MATCHING // 001d0f00 effEvolvePG__FP6ccChar OPEN: 9 of 49 words, register/schedule: tp and eff land in s1, s0 (retail s0, s1)
ccEffect *effEvolvePG( ccChar *tp )
{
    ccEffect *eff;

    eff = effc->NewEffect( -7 );
    if ( eff )
    {
        eff->lifeTime = 120;
        eff->targetPtr = tp;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
    }
    return eff;
}
#endif

/*
================
effGrowPG
================
*/
int effGrowPG( ccChar *tp )
{
    float p[4];
    ccParticleGenerator *gp;

    gp = new ccParticleGenerator( &particleGeneratorTbl[129], 0, 0, 0, 0 );
    sceVu0CopyVector( p, tp->pos );
    p[2] = 0.5f * tp->base->height;
    sceVu0CopyVector( gp->pos, p );
    startParticleGenerator( gp );
    return 1;
}

/*
================
effMagicAttackSign
================
*/
int effMagicAttackSign( ccChar *tp, int atr )
{
    ccParticleGenerator *gp;
    float pp[4];
    int p2;
    int p1;

    switch ( atr )
    {
    case 4:
        p1 = 136;
        p2 = 140;
        break;
    case 8:
        p1 = 130;
        p2 = 137;
        break;
    case 16:
        p1 = 131;
        p2 = 139;
        break;
    case 32:
        p1 = 133;
        p2 = 138;
        break;
    case 64:
        p1 = 132;
        p2 = 140;
        break;
    case 128:
        p1 = 134;
        p2 = 141;
        break;
    default:
        return 0;
    }
    gp = new ccParticleGenerator( &particleGeneratorTbl[p1], 0, 0, 0, 0 );
    ccVu0ZeroVector( pp );
    pp[2] = 20.0f;
    sceVu0CopyVector( gp->offset, pp );
    gp->SyncPos( CharPosPtr( tp ) );
    startParticleGenerator( gp );
    gp = new ccParticleGenerator( &particleGeneratorTbl[p2], 0, 0, 0, 0 );
    gp->SyncPos( CharPosPtr( tp ) );
    startParticleGenerator( gp );
    return 1;
}

/*
================
effUpheavalFragment
================
*/
ccEffect *effUpheavalFragment( sceVu0FVECTOR p, sceVu0FVECTOR r, float v, int n, int atr )
{
    ccEffect *eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    int life;
    float x;
    int p1;
    int p2;
    int p3;
    ccEff *tex;

    life = -1;
    p2 = life;
    p3 = life;
    for ( i = 0; i < n; i++ )
    {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD( ( rn << 8 ) & 0xfc00 );
        a[2] = DEG2RAD( 6144 - ( rn & 0xfc0 ) );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, a );
        ccVu0ClearVector( a );
        a[1] = -1.0f;
        sceVu0ApplyMatrix( a, m, a );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, r );
        sceVu0ApplyMatrix( a, m, a );
        switch ( atr )
        {
        case 0:
            p1 = ( rand() >> 3 ) % 4 + 42;
            life = 45;
            break;
        case 1:
            p1 = ( rand() >> 3 ) % 4 + 46;
            life = 45;
            break;
        case 2:
            p1 = 50;
            p2 = ( rand() >> 3 ) % 4;
            life = 25;
            break;
        case 3:
            p1 = 51;
            p2 = 151;
            p3 = 150;
            life = 25;
            break;
        }
        eff = effc->NewEffect( p1 );
        if ( eff )
        {
            eff->lifeTime = life;
            sceVu0CopyVector( eff->pos, p );
            if ( atr == 2 )
            {
                tex = (ccEff *)eff->effPtr;
                tex->patNum = p2;
                tex->rotate = DEG2RAD( ( rand() >> 3 ) & 0xf800 );
            }
            if ( atr == 3 )
            {
                ( (ccEff *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( p2 ), (ccClutChunk *)ccParticleAdrs( p3 ) );
            }
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->speed, a, v * x );
            eff->velocity = v;
            eff->rotSpeed[0] = ( rn >> 4 ) & 0x3c0;
            eff->rotSpeed[2] = ( rn >> 8 ) & 0x3c0;
            if ( atr == 0 )
            {
                sceVu0ScaleVector( a, oneVector, 0.3f );
                sceVu0CopyVector( eff->scale, a );
            }
            if ( atr == 1 )
            {
                sceVu0ScaleVector( a, oneVector, 0.3f );
                sceVu0CopyVector( eff->scale, a );
            }
            if ( atr == 0 || atr == 1 )
            {
                ( (ccClump *)eff->effPtr )->SetFogSw( 1 );
            }
            if ( atr == 2 )
            {
                ( (ccEff *)eff->effPtr )->SetFogSw( 1 );
            }
        }
    }
    return eff;
}

/*
================
effUpheavalFlash
================
*/
ccEffect *effUpheavalFlash( float *p, sceVu0FVECTOR r, float v, int n, int atr )
{
    ccEffect *eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    float x;
    int p1;
    int p2;
    int p3;

    p2 = -1;
    p3 = p2;
    for ( i = 0; i < n; i++ )
    {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD( ( rn << 8 ) & 0xfc00 );
        a[2] = DEG2RAD( 6144 - ( rn & 0xfc0 ) );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, a );
        ccVu0ClearVector( a );
        a[1] = -1.0f;
        sceVu0ApplyMatrix( a, m, a );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, r );
        sceVu0ApplyMatrix( a, m, a );
        switch ( atr )
        {
        case 0:
            p1 = 52;
            p2 = 121;
            p3 = 118;
            break;
        case 1:
            p1 = 53;
            break;
        case 2:
            p1 = 54;
            p2 = 119;
            p3 = 118;
            break;
        case 3:
            p1 = 55;
            p2 = 120;
            p3 = 118;
            break;
        }
        eff = effc->NewEffect( p1 );
        if ( eff )
        {
            sceVu0CopyVector( eff->pos, p );
            eff->lifeTime = 25;
            ( (ccEff *)eff->effPtr )->patNum = ( rand() >> 3 ) % 4;
            if ( p2 != -1 )
            {
                ( (ccEff *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( p2 ), (ccClutChunk *)ccParticleAdrs( p3 ) );
            }
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->speed, a, v * x );
            eff->velocity = v;
            eff->rotSpeed[0] = ( rn >> 4 ) & 0x3c0;
            eff->rotSpeed[2] = ( rn >> 8 ) & 0x3c0;
        }
    }
    return eff;
}

/*
================
effSummonsRing
================
*/
ccEffect *effSummonsRing( float *p, int atr, int lvl, int sw )
{
    ccParticleGenerator *gp;
    ccEffect *eff;
    int p1;
    int p2;

    eff = effc->NewEffect( 56 );
    if ( eff )
    {
        eff->lifeTime = 40;
        switch ( atr )
        {
        case 4:
            p1 = 0;
            p2 = 167;
            break;
        case 8:
            p1 = 1;
            p2 = 0;
            break;
        case 16:
            p1 = 2;
            p2 = 162;
            break;
        case 32:
            p1 = 3;
            p2 = 164;
            break;
        case 64:
            p1 = 4;
            p2 = 163;
            break;
        case 128:
            p1 = 5;
            p2 = 165;
            break;
        default:
            p1 = 6;
            p2 = 166;
            break;
        }
        eff->param = atr;
        eff->level = lvl;
        sceVu0CopyVector( eff->pos, p );
        eff->flags = sw;
        if ( p2 )
        {
            ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
            ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( p2 ), (ccClutChunk *)ccParticleAdrs( 161 ) );
        }
        gp = new ccParticleGenerator( &particleGeneratorTbl[p1 + 150], 0, 0, 0, 0 );
        sceVu0CopyVector( gp->pos, p );
        startParticleGenerator( gp );
    }
    return eff;
}

/*
================
effSummonsElement
================
*/
ccEffect *effSummonsElement( float *p, float ofs, float dd, int atr, int sp )
{
    float pos[4];
    ccEffect *eff;
    int p2;

    switch ( atr )
    {
    case 4:
        p2 = 57;
        break;
    case 8:
        p2 = 58;
        break;
    case 16:
        p2 = 59;
        break;
    case 32:
        p2 = 60;
        break;
    case 64:
        p2 = 61;
        break;
    case 128:
        p2 = 62;
        break;
    default:
        p2 = 63;
        if ( sp == 1 )
        {
            p2 = 164;
        }
        if ( sp == 2 )
        {
            p2 = 165;
        }
        break;
    }
    eff = effc->NewEffect( p2 );
    if ( eff )
    {
        eff->lifeTime = 65;
        sceVu0CopyVector( eff->pos, p );
        pos[0] = 0.5f * ofs;
        pos[1] = 50.0f + pos[0];
        pos[0] = pos[0] + p[2];
        sceVu0CopyVector( eff->offset, pos );
        eff->rotSpeed[2] = RAD2DEG( dd );
    }
    return eff;
}

/*
================
effSummonsShockWave
================
*/
ccEffect *effSummonsShockWave( float *p, int atr, int lvl )
{
    ccEffect *eff;
    int i;
    int p1;
    int p2;

    for ( i = 0; i < 3; i++ )
    {
        eff = effc->NewEffect( 64 );
        if ( eff )
        {
            eff->lifeTime = 20;
            switch ( atr )
            {
            case 4:
                p2 = 223;
                break;
            case 8:
                p2 = 0;
                break;
            case 16:
                p2 = 218;
                break;
            case 32:
                p2 = 220;
                break;
            case 64:
                p2 = 219;
                break;
            case 128:
                p2 = 221;
                break;
            default:
                p2 = 222;
                break;
            }
            eff->param = i;
            eff->level = lvl;
            sceVu0CopyVector( eff->pos, p );
            if ( p2 )
            {
                ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
                ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( p2 ), (ccClutChunk *)ccParticleAdrs( 217 ) );
            }
        }
    }
    eff = effc->NewEffect( 65 );
    if ( eff )
    {
        eff->lifeTime = 40;
        switch ( atr )
        {
        case 4:
            p2 = 216;
            break;
        case 8:
            p2 = 0;
            break;
        case 16:
            p2 = 211;
            break;
        case 32:
            p2 = 213;
            break;
        case 64:
            p2 = 212;
            break;
        case 128:
            p2 = 214;
            break;
        default:
            p2 = 215;
            break;
        }
        sceVu0CopyVector( eff->pos, p );
        if ( p2 )
        {
            ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
            ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( p2 ), (ccClutChunk *)ccParticleAdrs( 210 ) );
        }
    }
    return eff;
}

/*
================
effSmmonsFragment
================
*/
ccEffect *effSmmonsFragment( sceVu0FVECTOR p, sceVu0FVECTOR r, float v, int num, int atr )
{
    ccEffect *eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    int t;
    float x;
    int p1;
    int p2;
    ccEff *tex;

    for ( i = 0; i < num; i++ )
    {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD( ( rn << 8 ) & 0xfc00 );
        a[2] = DEG2RAD( 6144 - ( rn & 0xfc0 ) );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, a );
        ccVu0ClearVector( a );
        a[1] = -1.0f;
        sceVu0ApplyMatrix( a, m, a );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, r );
        sceVu0ApplyMatrix( a, m, a );
        t = 0;
        switch ( atr )
        {
        case 4:
            p1 = ( rand() >> 3 ) % 4 + 66;
            break;
        case 8:
            p1 = ( rand() >> 3 ) % 4 + 70;
            break;
        case 16:
            p1 = 74;
            p2 = 155;
            t = 1;
            break;
        case 32:
            p1 = 75;
            p2 = ( rand() >> 3 ) % 4;
            t = 2;
            break;
        case 64:
            p1 = 76;
            break;
        case 128:
            p1 = 77;
            break;
        default:
            p1 = 78;
            break;
        }
        eff = effc->NewEffect( p1 );
        if ( eff )
        {
            eff->lifeTime = 45;
            sceVu0CopyVector( eff->pos, p );
            if ( t == 1 )
            {
                ( (ccEff *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( p2 ), (ccClutChunk *)ccParticleAdrs( 154 ) );
            }
            if ( t == 2 )
            {
                ( (ccEff *)eff->effPtr )->patNum = p2;
            }
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->speed, a, v * x );
            eff->velocity = v;
            eff->rotSpeed[0] = ( rn >> 4 ) & 0x3c0;
            eff->rotSpeed[2] = ( rn >> 8 ) & 0x3c0;
            if ( atr == 4 )
            {
                sceVu0ScaleVector( a, oneVector, 0.3f );
                sceVu0CopyVector( eff->scale, a );
            }
            if ( atr == 8 )
            {
                sceVu0ScaleVector( a, oneVector, 0.3f );
                sceVu0CopyVector( eff->scale, a );
            }
            if ( atr == 32 )
            {
                tex = (ccEff *)eff->effPtr;
                tex->rotate = DEG2RAD( ( rand() >> 3 ) & 0xf800 );
            }
            switch ( atr & 0xfc )
            {
            case 4:
            case 8:
                ( (ccClump *)eff->effPtr )->SetFogSw( 1 );
                break;
            }
        }
    }
    return eff;
}

/*
================
effPhysicalSkillHitShockWave
================
*/
ccEffect *effPhysicalSkillHitShockWave( float *p, int atr )
{
    ccEffect *eff;
    float sp[4];
    int i;
    int p1;
    int p2;
    int p3;
    int af;

    af = 1;
    ccVu0ZeroVector( sp );
    sp[0] = DEG2RAD( -16384 );
    switch ( atr )
    {
    case 4:
        p1 = 167;
        p2 = 219;
        p3 = 212;
        effSmokeRock( p, sp, 30.0f, 0, 8, -1 );
        break;
    case 8:
        p1 = 0;
        p2 = 0;
        p3 = 0;
        effSmokeIce( p, sp, 30.0f, 0.5f, 8 );
        break;
    case 16:
        p1 = 162;
        p2 = 218;
        p3 = 211;
        effSmokeSparks( p, sp, 30.0f, 2.0f, 8 );
        break;
    case 32:
        p1 = 164;
        p2 = 220;
        p3 = 213;
        effSmokeLeaf( p, sp, 30.0f, 1.0f, 16 );
        break;
    case 64:
        p1 = 163;
        p2 = 219;
        p3 = 212;
        effSmokeElectric( p, sp, 30.0f, 1.0f, 16 );
        break;
    case 128:
        p1 = 165;
        p2 = 221;
        p3 = 214;
        effSmokeSmoke( p, sp, 30.0f, 2.0f, 8 );
        break;
    default:
        p1 = 166;
        p2 = 222;
        p3 = 215;
        af = 0;
        break;
    }
    if ( af )
    {
        effRadiateSomething( p, sp, 30.0f, atr, 8 );
    }
    if ( checkCameraShakeRange( p ) )
    {
        cameraShake( 0, 2, 10, 0 );
    }
    ccSeOn3D( 35, p );
    for ( i = 0; i < 5; i++ )
    {
        switch ( i )
        {
        case 0:
            eff = effc->NewEffect( 79 );
            if ( eff )
            {
                eff->lifeTime = 15;
                eff->param = i;
                eff->level = 1;
                sceVu0CopyVector( eff->pos, p );
                if ( p1 )
                {
                    ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
                    ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( p1 ), (ccClutChunk *)ccParticleAdrs( 161 ) );
                }
            }
            break;
        case 1:
        case 2:
            eff = effc->NewEffect( 80 );
            if ( eff )
            {
                eff->lifeTime = 15;
                eff->param = i - 1;
                eff->level = 1;
                sceVu0CopyVector( eff->pos, p );
                if ( p2 )
                {
                    ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
                    ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( p2 ), (ccClutChunk *)ccParticleAdrs( 217 ) );
                }
            }
            break;
        case 3:
        case 4:
            eff = effc->NewEffect( 81 );
            if ( eff )
            {
                eff->lifeTime = 20;
                eff->param = i - 3;
                eff->level = 1;
                sceVu0CopyVector( eff->pos, p );
                if ( p3 )
                {
                    ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
                    ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( p3 ), (ccClutChunk *)ccParticleAdrs( 210 ) );
                }
            }
            break;
        }
    }
    return eff;
}

/*
================
effSkillExecRing
================
*/
ccEffect *effSkillExecRing( ccChar *tp, float *ofst, int atr, int flag )
{
    ccEffect *eff;
    int p2;

    switch ( atr & 0xfc )
    {
    case 4:
        p2 = 200;
        break;
    case 8:
        p2 = 198;
        break;
    case 16:
        p2 = 199;
        break;
    case 32:
        p2 = 0;
        break;
    case 64:
        p2 = 200;
        break;
    case 128:
        p2 = 201;
        break;
    default:
        p2 = 203;
        break;
    }
    eff = effc->NewEffect( 82 );
    if ( eff )
    {
        eff->lifeTime = 20;
        eff->param = flag;
        sceVu0CopyVector( eff->offset, ofst );
        eff->posPtr = &tp->pos;
        if ( p2 )
        {
            ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
            ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( p2 ), (ccClutChunk *)ccParticleAdrs( 197 ) );
        }
    }
    return eff;
}

/*
================
effSkillExecForceRing
================
*/
ccEffect *effSkillExecForceRing( ccChar *tp, int atr, int flag )
{
    ccEffect *eff;
    int p2;

    switch ( atr & 0xfc )
    {
    case 4:
        p2 = 181;
        break;
    case 8:
        p2 = 0;
        break;
    case 16:
        p2 = 176;
        break;
    case 32:
        p2 = 178;
        break;
    case 64:
        p2 = 177;
        break;
    case 128:
        p2 = 179;
        break;
    default:
        p2 = 180;
        break;
    }
    eff = effc->NewEffect( 83 );
    if ( eff )
    {
        eff->lifeTime = 30;
        eff->param = flag;
        eff->posPtr = &tp->pos;
        if ( p2 )
        {
            ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
            ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( p2 ), (ccClutChunk *)ccParticleAdrs( 175 ) );
        }
    }
    return eff;
}

/*
================
effSkillExecForceRing2
================
*/
ccEffect *effSkillExecForceRing2( ccChar *tp, int atr, int flag )
{
    ccEffect *eff;
    int p2;

    switch ( atr & 0xfc )
    {
    case 4:
        p2 = 167;
        break;
    case 8:
        p2 = 0;
        break;
    case 16:
        p2 = 162;
        break;
    case 32:
        p2 = 164;
        break;
    case 64:
        p2 = 163;
        break;
    case 128:
        p2 = 165;
        break;
    default:
        p2 = 166;
        break;
    }
    eff = effc->NewEffect( 84 );
    if ( eff )
    {
        eff->lifeTime = 30;
        eff->param = flag;
        eff->posPtr = &tp->pos;
        if ( p2 )
        {
            ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
            ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( p2 ), (ccClutChunk *)ccParticleAdrs( 161 ) );
        }
    }
    return eff;
}

/*
================
effSkillExecSummonsCircle
================
*/
ccEffect *effSkillExecSummonsCircle( ccChar *tp, float *ofst, int atr, int flag )
{
    ccEffect *eff;
    int p2;

    switch ( atr & 0xfc )
    {
    case 4:
        p2 = 230;
        break;
    case 8:
        p2 = 0;
        break;
    case 16:
        p2 = 225;
        break;
    case 32:
        p2 = 227;
        break;
    case 64:
        p2 = 226;
        break;
    case 128:
        p2 = 228;
        break;
    default:
        p2 = 229;
        break;
    }
    eff = effc->NewEffect( 85 );
    if ( eff )
    {
        eff->lifeTime = 25;
        eff->param = flag;
        sceVu0CopyVector( eff->offset, ofst );
        eff->posPtr = &tp->pos;
        if ( p2 )
        {
            SetEffClut( (ccEff *)eff->effPtr, (ccClutChunk *)ccParticleAdrs( p2 ) );
        }
    }
    return eff;
}

/*
================
effSkillExecCircle
================
*/
ccEffect *effSkillExecCircle( ccChar *tp, float *ofst, int atr, int flag )
{
    ccEffect *eff;
    int p2;

    switch ( atr & 0xfc )
    {
    case 4:
        p2 = 130;
        break;
    case 8:
        p2 = 126;
        break;
    case 16:
        p2 = 127;
        break;
    case 32:
        p2 = 0;
        break;
    case 64:
        p2 = 128;
        break;
    case 128:
        p2 = 129;
        break;
    default:
        p2 = 131;
        break;
    }
    eff = effc->NewEffect( 86 );
    if ( eff )
    {
        eff->lifeTime = 25;
        eff->param = flag;
        sceVu0CopyVector( eff->offset, ofst );
        eff->posPtr = &tp->pos;
        if ( p2 )
        {
            SetEffClut( (ccEff *)eff->effPtr, (ccClutChunk *)ccParticleAdrs( p2 ) );
        }
    }
    return eff;
}

/*
================
effSkillStart
================
*/
ccEffect *effSkillStart( ccChar *tp, int id, int item, int sw )
{
    return effSkillStart( tp, ccGetSkillParam( id ), item, sw );
}

/*
================
effSkillStart
================
*/
ccEffect *effSkillStart( ccChar *tp, ccSkillParam *skp, int item, int sw )
{
    ccParticleGenerator *gp;
    ccEffect *eff;
    float pos[4];
    int atr;
    int p1;

    atr = skp->type;
    if ( ccSkillCheckType( skp ) )
    {
        if ( sw )
        {
            p1 = 178;
        }
        else
        {
            p1 = 164;
        }
    }
    else
    {
        if ( sw )
        {
            p1 = 171;
        }
        else
        {
            p1 = 157;
        }
    }
    switch ( atr & 0xfc )
    {
    case 4:
        break;
    case 8:
        p1 += 1;
        break;
    case 16:
        p1 += 2;
        break;
    case 32:
        p1 += 3;
        break;
    case 64:
        p1 += 4;
        break;
    case 128:
        p1 += 5;
        break;
    default:
        p1 += 6;
        break;
    }
    gp = new ccParticleGenerator( &particleGeneratorTbl[p1], 0, 0, 0, 0 );
    if ( gp )
    {
        ccVu0ZeroVector( pos );
        if ( sw )
        {
            pos[2] = tp->base->height;
        }
        sceVu0CopyVector( gp->offset, pos );
        gp->SyncPos( CharPosPtr( tp ) );
        startParticleGenerator( gp );
    }
    ccVu0ZeroVector( pos );
    pos[2] = tp->base->height;
    effSkillExecRing( tp, pos, atr, sw );
    if ( sw )
    {
        p1 = -13;
    }
    else
    {
        p1 = -12;
    }
    eff = effc->NewEffect( p1 );
    if ( eff )
    {
        eff->lifeTime = 7;
        eff->param = atr;
        eff->flags = ccSkillCheckType( skp );
        sceVu0CopyVector( eff->offset, pos );
        eff->targetPtr = tp;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
    }
    if ( item == 0 )
    {
        effSkillExecForceRing2( tp, atr, sw );
        effSkillExecForceRing( tp, atr, sw );
    }
    sceVu0CopyVector( pos, tp->pos );
    if ( tp->base->type & 0x0700000f )
    {
        ccSeOn3D( 104, pos );
    }
    else if ( tp->base->type & 0xe0 )
    {
        ccSeOn3D( 159, pos );
    }
    return eff;
}

/*
================
effSkillStartEffect
================
*/
ccEffect *effSkillStartEffect( ccChar *tp, int atr, int sw )
{
    ccParticleGenerator *gp;
    ccEffect *eff;
    float pos[4];
    int p1;

    if ( sw )
    {
        p1 = 178;
    }
    else
    {
        p1 = 164;
    }
    switch ( atr & 0xfc )
    {
    case 4:
        break;
    case 8:
        p1 += 1;
        break;
    case 16:
        p1 += 2;
        break;
    case 32:
        p1 += 3;
        break;
    case 64:
        p1 += 4;
        break;
    case 128:
        p1 += 5;
        break;
    default:
        p1 += 6;
        break;
    }
    gp = new ccParticleGenerator( &particleGeneratorTbl[p1], 0, 0, 0, 0 );
    if ( gp )
    {
        ccVu0ZeroVector( pos );
        if ( sw )
        {
            pos[2] = tp->base->height;
        }
        sceVu0CopyVector( gp->offset, pos );
        gp->SyncPos( CharPosPtr( tp ) );
        startParticleGenerator( gp );
    }
    ccVu0ZeroVector( pos );
    pos[2] = tp->base->height;
    effSkillExecRing( tp, pos, atr, sw );
    if ( sw )
    {
        p1 = -13;
    }
    else
    {
        p1 = -12;
    }
    eff = effc->NewEffect( p1 );
    if ( eff )
    {
        eff->lifeTime = 7;
        eff->param = atr;
        eff->flags = 1;
        sceVu0CopyVector( eff->offset, pos );
        eff->targetPtr = tp;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
    }
    effSkillExecForceRing2( tp, atr, sw );
    effSkillExecForceRing( tp, atr, sw );
    sceVu0CopyVector( pos, tp->pos );
    if ( tp->base->type & 0x0700000f )
    {
        ccSeOn3D( 104, pos );
    }
    else if ( tp->base->type & 0xe0 )
    {
        ccSeOn3D( 159, pos );
    }
    return eff;
}

/*
================
effSkillTornadeRings
================
*/
ccEffect *effSkillTornadeRings( ccChar *tp, int atr, int level )
{
    float tt[4];

    if ( ccCheckTarget( tp ) )
    {
        sceVu0CopyVector( tt, tp->pos );
        return effSkillTornadeRingsPos( tt, atr, level );
    }
    return 0;
}

/*
================
effSkillTornadeRingsPos
================
*/
ccEffect *effSkillTornadeRingsPos( float *tpos, int atr, int level )
{
    ccEffect *eff;
    ccParticleGenerator *gp;
    float p[4];
    int i;
    int tx[4];

    switch ( atr & 0xfc )
    {
    case 4:
        tx[0] = 181;
        tx[1] = 223;
        tx[2] = 216;
        tx[3] = 114;
        break;
    case 8:
        tx[0] = 0;
        tx[1] = 0;
        tx[2] = 0;
        tx[3] = 110;
        break;
    case 16:
        tx[0] = 176;
        tx[1] = 218;
        tx[2] = 211;
        tx[3] = 151;
        break;
    case 32:
        tx[0] = 178;
        tx[1] = 220;
        tx[2] = 213;
        tx[3] = 153;
        break;
    case 64:
        tx[0] = 177;
        tx[1] = 219;
        tx[2] = 212;
        tx[3] = 152;
        break;
    }
    eff = effc->NewEffect( 89 );
    if ( eff )
    {
        eff->lifeTime = 60;
        eff->param = level - 1;
        eff->temp[0].i = 1;
        sceVu0CopyVector( eff->posT, tpos );
        sceVu0CopyVector( eff->pos, tpos );
        if ( tx[0] )
        {
            ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
            ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( tx[0] ), (ccClutChunk *)ccParticleAdrs( 175 ) );
        }
    }
    for ( i = 0; i < 2; i++ )
    {
        eff = effc->NewEffect( 90 );
        if ( eff )
        {
            eff->lifeTime = 60;
            eff->param = level - 1;
            eff->flags = i;
            eff->temp[0].i = 1;
            sceVu0CopyVector( eff->posT, tpos );
            sceVu0CopyVector( eff->pos, tpos );
            if ( tx[1] )
            {
                ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
                ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( tx[1] ), (ccClutChunk *)ccParticleAdrs( 217 ) );
            }
        }
    }
    for ( i = 0; i < 4; i++ )
    {
        eff = effc->NewEffect( 91 );
        if ( eff )
        {
            eff->lifeTime = 60;
            eff->param = level - 1;
            eff->flags = i;
            eff->temp[0].i = 1;
            sceVu0CopyVector( eff->posT, tpos );
            sceVu0CopyVector( eff->pos, tpos );
            if ( tx[2] )
            {
                ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
                ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( tx[2] ), (ccClutChunk *)ccParticleAdrs( 210 ) );
            }
        }
    }
    if ( level >= 2 )
    {
        gp = new ccParticleGenerator( &particleGeneratorTbl[level + 191], &skillTornadeSmokePFF1[level - 1], &skillTornadeSmokePFF2[level - 1], &skillTornadeSmokePFF3[level - 1], 0 );
        sceVu0CopyVector( p, tpos );
        sceVu0CopyVector( gp->pos, p );
        gp->pTexMod = tx[3];
        startParticleGenerator( gp );
        if ( atr & 0x40 )
        {
            effSkillTornadeThunderPos( tpos, level );
        }
        else
        {
            p[0] = DEG2RAD( skillTornadeSmokePFF2[level - 1].rotate * 2 );
            p[1] = 0.25f * particleGeneratorTbl[level + 191].pIV;
            p[2] = 0.75f * skillTornadeSmokePFF1[level - 1].force[2];
            p[3] = particleGeneratorTbl[level + 191].gRadius;
            effSkillTornadeObjectPos( tpos, p, atr, level );
        }
    }
    return eff;
}

/*
================
effSkillTornadeRingsPos
================
*/
ccEffect *effSkillTornadeRingsPos( float *tpos, float *offset, int atr, int level )
{
    ccEffect *eff;
    float pos[4];
    int i;
    float p[4];
    int tx[3];

    ccTransPosFW2LW( pos, tpos );
    switch ( atr & 0xfc )
    {
    case 4:
        tx[0] = 181;
        tx[1] = 223;
        tx[2] = 216;
        break;
    case 8:
        tx[0] = 0;
        tx[1] = 0;
        tx[2] = 0;
        break;
    case 16:
        tx[0] = 176;
        tx[1] = 218;
        tx[2] = 211;
        break;
    case 32:
        tx[0] = 178;
        tx[1] = 220;
        tx[2] = 213;
        break;
    case 64:
        tx[0] = 177;
        tx[1] = 219;
        tx[2] = 212;
        break;
    }
    eff = effc->NewEffect( 89 );
    if ( eff )
    {
        eff->lifeTime = 60;
        eff->param = level - 1;
        eff->temp[0].i = 1;
        sceVu0CopyVector( eff->pos, pos );
        sceVu0CopyVector( eff->posT, pos );
        sceVu0CopyVector( eff->offset, offset );
        if ( tx[0] )
        {
            ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
            ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( tx[0] ), (ccClutChunk *)ccParticleAdrs( 175 ) );
        }
    }
    for ( i = 0; i < 2; i++ )
    {
        eff = effc->NewEffect( 90 );
        if ( eff )
        {
            eff->lifeTime = 60;
            eff->param = level - 1;
            eff->flags = i;
            eff->temp[0].i = 1;
            sceVu0CopyVector( eff->pos, pos );
            sceVu0CopyVector( eff->posT, pos );
            sceVu0CopyVector( eff->offset, offset );
            if ( tx[1] )
            {
                ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
                ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( tx[1] ), (ccClutChunk *)ccParticleAdrs( 217 ) );
            }
        }
    }
    for ( i = 0; i < 4; i++ )
    {
        eff = effc->NewEffect( 91 );
        if ( eff )
        {
            eff->lifeTime = 60;
            eff->param = level - 1;
            eff->flags = i;
            eff->temp[0].i = 1;
            sceVu0CopyVector( eff->pos, pos );
            sceVu0CopyVector( eff->posT, pos );
            sceVu0CopyVector( eff->offset, offset );
            if ( tx[2] )
            {
                ( (ccClump *)eff->effPtr )->Duplicate( 14336 );
                ( (ccClump *)eff->effPtr )->ChangeClut( (ccClutChunk *)ccParticleAdrs( tx[2] ), (ccClutChunk *)ccParticleAdrs( 210 ) );
            }
        }
    }
    if ( level >= 2 )
    {
        if ( atr & 0x40 )
        {
            effSkillTornadeThunderPos( pos, offset, level );
        }
        else
        {
            p[0] = DEG2RAD( skillTornadeSmokePFF2[level - 1].rotate * 2 );
            p[1] = 0.25f * particleGeneratorTbl[level + 191].pIV;
            p[2] = 0.75f * skillTornadeSmokePFF1[level - 1].force[2];
            p[3] = particleGeneratorTbl[level + 191].gRadius;
            effSkillTornadeObjectPos( pos, offset, p, atr, level );
        }
    }
    return eff;
}

/*
================
effSkillTornadeSmoke
================
*/
void effSkillTornadeSmoke( float *tpos, float *offset, int atr, int )
{
    ccParticleGenerator *gp;
    int c;
    float p[4];
    float tposP[4];

    c = 1;
    switch ( atr & 0xfc )
    {
    case 4:
        c = 114;
        break;
    case 8:
        c = 110;
        break;
    case 16:
        c = 8;
        break;
    case 32:
        c = 112;
        break;
    case 64:
        c = 11;
        break;
    }
    gp = new ccParticleGenerator( &particleGeneratorTbl[196], 0, 0, 0, 0 );
    ccTransPosW2P( tposP, tpos );
    sceVu0AddVector( p, tposP, offset );
    ccTransPosP2W( p, p );
    p[2] += 40.0f;
    sceVu0CopyVector( gp->pos, p );
    gp->pTexMod = c;
    startParticleGenerator( gp );
}

/*
================
effDarkSmoke
================
*/
ccEffect *effDarkSmoke( float *p, float *r, float v, int n )
{
    ccParticleGenerator *gp;
    ccEffect *eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    float x;

    for ( i = 0; i < n; i++ )
    {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD( ( rn << 8 ) & 0xfc00 );
        a[2] = DEG2RAD( ( rn & 0xf00 ) + 4096 );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, a );
        ccVu0ClearVector( a );
        a[1] = -1.0f;
        sceVu0ApplyMatrix( a, m, a );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, r );
        sceVu0ApplyMatrix( a, m, a );
        eff = effc->NewEffect( -15 );
        if ( eff )
        {
            eff->lifeTime = 60;
            sceVu0CopyVector( eff->pos, p );
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->speed, a, v * x );
            eff->velocity = v;
            eff->rotSpeed[0] = ( rn >> 4 ) & 0xf000;
            eff->rotSpeed[2] = ( rn >> 8 ) & 0xf000;
            gp = new ccParticleGenerator( &particleGeneratorTbl[189], 0, 0, 0, 0 );
            gp->pTexMod = 31;
            gp->SyncPos( eff->pos );
            startParticleGenerator( gp );
        }
    }
    return eff;
}

/*
================
effRadiateSomething
================
*/
ccEffect *effRadiateSomething( float *p, float *r, float v, int atr, int n )
{
    ccEffect *eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    int tex;
    int pat;
    int clt;
    float x;
    float sc;

    pat = 0;
    clt = 0;
    switch ( atr & 0xfc )
    {
    case 4:
        tex = ( ( rand() >> 3 ) & 3 ) + 134;
        sc = 0.5f;
        break;
    case 8:
        tex = ( ( rand() >> 3 ) & 3 ) + 114;
        sc = 0.5f;
        break;
    case 16:
        tex = 118;
        pat = ( rand() >> 3 ) & 7;
        clt = 151;
        sc = 1.0f;
        break;
    case 32:
        tex = 119;
        pat = ( rand() >> 3 ) & 3;
        clt = 153;
        sc = 1.0f;
        break;
    case 64:
        tex = 120;
        pat = ( rand() >> 3 ) & 7;
        clt = 145;
        sc = 1.0f;
        break;
    case 128:
        tex = 121;
        pat = ( rand() >> 3 ) & 3;
        sc = 1.0f;
        break;
    }
    for ( i = 0; i < n; i++ )
    {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD( ( rn << 8 ) & 0xfc00 );
        a[2] = DEG2RAD( ( rn & 0xf00 ) + 4096 );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, a );
        ccVu0ClearVector( a );
        a[1] = -1.0f;
        sceVu0ApplyMatrix( a, m, a );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, r );
        sceVu0ApplyMatrix( a, m, a );
        eff = effc->NewEffect( tex );
        if ( eff )
        {
            eff->lifeTime = 25;
            sceVu0CopyVector( eff->pos, p );
            eff->texAnmPat = pat;
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->scale, oneVector, sc * x );
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->speed, a, v * x );
            eff->velocity = v;
            eff->rotSpeed[0] = ( rn >> 4 ) & 0xf000;
            eff->rotSpeed[2] = ( rn >> 8 ) & 0xf000;
            if ( clt )
            {
                SetEffClut( (ccEff *)eff->effPtr, (ccClutChunk *)ccParticleAdrs( clt ) );
            }
            switch ( atr & 0xfc )
            {
            case 4:
            case 8:
                ( (ccClump *)eff->effPtr )->SetFogSw( 1 );
                break;
            }
        }
    }
    return eff;
}

/*
================
effRadiateSomething2
================
*/
ccEffect *effRadiateSomething2( float *p, float *r, float v, int atr, int n )
{
    ccEffect *eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    int tex;
    int pat;
    int clt;
    float x;
    float sc;

    pat = 0;
    clt = 0;
    switch ( atr & 0xfc )
    {
    case 4:
        tex = ( ( rand() >> 3 ) & 3 ) + 134;
        sc = 0.5f;
        break;
    case 8:
        tex = ( ( rand() >> 3 ) & 3 ) + 155;
        sc = 0.5f;
        break;
    case 16:
        tex = 159;
        pat = ( rand() >> 3 ) & 7;
        clt = 151;
        sc = 1.0f;
        break;
    case 32:
        tex = 160;
        pat = ( rand() >> 3 ) & 3;
        clt = 153;
        sc = 1.0f;
        break;
    case 64:
        tex = 161;
        pat = ( rand() >> 3 ) & 7;
        clt = 145;
        sc = 1.0f;
        break;
    case 128:
        tex = 162;
        pat = ( rand() >> 3 ) & 3;
        sc = 1.0f;
        break;
    default:
        tex = 163;
        sc = 1.0f;
        break;
    }
    for ( i = 0; i < n; i++ )
    {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD( ( rn << 8 ) & 0xfc00 );
        a[2] = DEG2RAD( ( rn & 0xf00 ) + 4096 );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, a );
        ccVu0ClearVector( a );
        a[1] = -1.0f;
        sceVu0ApplyMatrix( a, m, a );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, r );
        sceVu0ApplyMatrix( a, m, a );
        eff = effc->NewEffect( tex );
        if ( eff )
        {
            eff->lifeTime = 25;
            sceVu0CopyVector( eff->pos, p );
            eff->texAnmPat = pat;
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->scale, oneVector, sc * x );
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->speed, a, v * x );
            eff->velocity = v;
            eff->rotSpeed[0] = ( rn >> 4 ) & 0xf000;
            eff->rotSpeed[2] = ( rn >> 8 ) & 0xf000;
            if ( clt )
            {
                SetEffClut( (ccEff *)eff->effPtr, (ccClutChunk *)ccParticleAdrs( clt ) );
            }
            switch ( atr & 0xfc )
            {
            case 4:
            case 8:
                ( (ccClump *)eff->effPtr )->SetFogSw( 1 );
                break;
            }
        }
    }
    return eff;
}

/*
================
effSkillTornadeObjectPos
================
*/
void effSkillTornadeObjectPos( float *tpos, float *v, int atr, int level )
{
    ccEffect *eff;

    eff = effc->NewEffect( -16 );
    if ( eff )
    {
        eff->lifeTime = 30;
        eff->level = level;
        eff->param = atr;
        sceVu0CopyVector( eff->speed, v );
        sceVu0CopyVector( eff->posT, tpos );
    }
}

/*
================
effSkillTornadeObjectPos
================
*/
void effSkillTornadeObjectPos( float *tpos, float *offset, float *v, int atr, int level )
{
    ccEffect *eff;

    eff = effc->NewEffect( -16 );
    if ( eff )
    {
        eff->lifeTime = 30;
        eff->level = level;
        eff->param = atr;
        sceVu0CopyVector( eff->speed, v );
        sceVu0CopyVector( eff->posT, tpos );
        sceVu0CopyVector( eff->offset, offset );
    }
}

/*
================
effSkillTornadeObjPos
================
*/
#ifdef NON_MATCHING // 001d57b0 effSkillTornadeObjPos__FPfPfPfi OPEN: 10 of 217 words, register/schedule: params land in s7,s8,s2,s1 (tpos,offset,v,atr) where retail has s8,s2,s1,s7; same rotation as the Fragment family
void effSkillTornadeObjPos( float *tpos, float *offset, float *v, int atr )
{
    ccEffect *eff;
    ccEff *tex;
    float s;
    int rn;
    int p1;
    int en;
    int tn;

    rn = rand() >> 3;
    p1 = rn & 3;
    switch ( atr & 0xfc )
    {
    case 4:
        en = p1 + 92;
        s = 0.1f * ( 0.5f * (float)( ( ( rn >> 2 ) % 7 ) + 3 ) );
        break;
    case 8:
        en = p1 + 96;
        s = 0.1f * (float)( ( ( rn >> 2 ) % 7 ) + 3 );
        break;
    case 16:
        en = 100;
        s = 0.1f * ( 4.0f * (float)( ( ( rn >> 2 ) % 7 ) + 3 ) );
        break;
    case 32:
        en = 101;
        s = 1.0f;
        break;
    }
    eff = effc->NewEffect( en );
    if ( eff )
    {
        eff->lifeTime = 35;
        sceVu0CopyVector( eff->speed, v );
        sceVu0CopyVector( eff->posT, tpos );
        eff->velocity = 0.1f * ( v[3] * (float)( ( rn & 0xff0 ) % 7 + 1 ) );
        eff->rotSpeed[2] = rn & 0xf000;
        sceVu0ScaleVector( eff->scale, oneVector, s );
        if ( atr & 0x30 )
        {
            tex = (ccEff *)eff->effPtr;
            eff->texAnmPat = p1;
            tex->rotate = DEG2RAD( ( rand() >> 3 ) & 0xf100 );
        }
        else
        {
            eff->rotSpeed[0] = ( rn >> 4 ) & 0xf000;
            eff->rotSpeed[1] = ( rn >> 8 ) & 0xf000;
        }
        switch ( atr & 0xfc )
        {
        case 4:
        case 8:
            ( (ccClump *)eff->effPtr )->SetFogSw( 1 );
            break;
        }
        sceVu0CopyVector( eff->offset, offset );
    }
}
#endif

/*
================
effSkillTornadeThunderPos
================
*/
void effSkillTornadeThunderPos( float *tpos, int level )
{
    ccEffect *eff;

    eff = effc->NewEffect( -17 );
    if ( eff )
    {
        eff->lifeTime = 30;
        eff->level = level;
        sceVu0CopyVector( eff->posT, tpos );
        eff->param = ( level - 1 ) * 4 + rand() % 4;
        ccSeOn3D( 68, tpos );
    }
}

/*
================
effSkillTornadeThunderPos
================
*/
void effSkillTornadeThunderPos( float *tpos, float *offset, int level )
{
    ccEffect *eff;

    eff = effc->NewEffect( -17 );
    if ( eff )
    {
        eff->lifeTime = 30;
        eff->level = level;
        sceVu0CopyVector( eff->posT, tpos );
        eff->param = ( level - 1 ) * 4 + rand() % 4;
        sceVu0CopyVector( eff->offset, offset );
        ccSeOn3D( 68, tpos );
    }
}

/*
================
effSkillChargeObject
================
*/
ccEffect *effSkillChargeObject( ccChar *tp, int atr, int lvl )
{
    ccEffect *eff;

    eff = effc->NewEffect( -18 );
    if ( eff )
    {
        eff->lifeTime = 200;
        eff->targetPtr = tp;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
        eff->param = atr;
        eff->level = lvl;
        eff->temp[0].i = 0;
        eff->temp[1].i = 0;
    }
    return eff;
}

/*
================
effSkillChargeObj
================
*/
void effSkillChargeObj( ccChar *tp, float r, int atr, int *sw, int wait )
{
    ccEffect *eff;
    float sc;
    float rr;
    float rz;
    float d1;
    float d2;
    float v;
    float sp[4];
    float cp[4];
    float deg[4];
    float ap[4];
    int rn;
    int p1;
    int en;
    ccEff *tex;

    v = -40.0f;
    rn = rand() >> 3;
    p1 = rn & 3;
    switch ( atr & 0xfc )
    {
    case 8:
        en = p1 + 102;
        sc = 0.1f * ( 0.5f * (float)( ( ( rn >> 2 ) % 7 ) + 3 ) );
        break;
    case 16:
        en = 106;
        sc = 0.1f * ( 4.0f * (float)( ( ( rn >> 2 ) % 7 ) + 3 ) );
        break;
    case 32:
        en = p1 + 107;
        sc = 1.0f;
        break;
    case 64:
        en = 111;
        sc = 0.1f * ( 0.5f * (float)( ( ( rn >> 2 ) % 7 ) + 3 ) );
        break;
    case 128:
        en = 112;
        sc = 0.1f * ( 2.0f * (float)( ( ( rn >> 2 ) % 7 ) + 3 ) );
        break;
    }
    eff = effc->NewEffect( en );
    if ( eff )
    {
        sceVu0CopyVector( cp, tp->pos );
        cp[2] += 0.5f * tp->base->height;
        rr = r + (float)( ( rn & 0xff0 ) % 20 ) - 10.0f;
        d1 = DEG2RAD( ( rn % 24576 ) - 9216 );
        rz = rr * cosf( d1 );
        d2 = DEG2RAD( ( rn >> 8 ) & 0xfc00 );
        sp[0] = rz * cosf( d2 );
        sp[1] = rz * sinf( d2 );
        sp[2] = rr * sinf( d1 );
        sceVu0AddVector( sp, sp, cp );
        sp[2] += 50.0f;
        if ( atr & 0x20 )
        {
            tex = (ccEff *)eff->effPtr;
            tex->rotate = DEG2RAD( ( rand() >> 3 ) & 0xf800 );
        }
        if ( atr & 0x80 )
        {
            ccVu0ZeroVector( deg );
            sceVu0CopyVector( ap, tp->pos );
            sceVu0SubVector( ap, ap, sp );
            deg[2] = DEG2RAD( RAD2DEG( atan2f( ap[1], ap[0] ) ) + 16384 );
            sceVu0CopyVector( eff->rot, deg );
        }
        switch ( atr & 0xfc )
        {
        case 8:
        case 32:
        case 128:
            ( (ccClump *)eff->effPtr )->SetFogSw( 1 );
            break;
        }
        sceVu0CopyVector( eff->pos, sp );
        eff->lifeTime = 60;
        eff->velocity = v;
        eff->speed[2] = effIV;
        eff->targetPtr = tp;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
        sceVu0ScaleVector( eff->scale, oneVector, sc );
        eff->temp[0].i = (int)sw;
        eff->temp[1].i = wait;
        eff->temp[2].f = rr;
        eff->param = atr;
    }
}

/*
================
effSmokeIce
================
*/
ccEffect *effSmokeIce( float *p, float *r, float v, float s, int n )
{
    ccParticleGenerator *gp;
    ccEffect *eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    float x;

    for ( i = 0; i < n; i++ )
    {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD( ( rn << 8 ) & 0xfc00 );
        a[2] = DEG2RAD( ( rn & 0xf00 ) + 4096 );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, a );
        ccVu0ClearVector( a );
        a[1] = -1.0f;
        sceVu0ApplyMatrix( a, m, a );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, r );
        sceVu0ApplyMatrix( a, m, a );
        eff = effc->NewEffect( ( rn & 0xf ) % 3 + 122 );
        if ( eff )
        {
            eff->lifeTime = 60;
            sceVu0CopyVector( eff->pos, p );
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->scale, oneVector, s * x );
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->speed, a, v * x );
            eff->velocity = v * x;
            eff->rotSpeed[0] = ( rn >> 4 ) & 0xf000;
            eff->rotSpeed[2] = ( rn >> 8 ) & 0xf000;
            ( (ccClump *)eff->effPtr )->SetFogSw( 1 );
            gp = new ccParticleGenerator( &particleGeneratorTbl[85], 0, 0, 0, 0 );
            gp->SyncPos( eff->pos );
            gp->pTexMod = 110;
            startParticleGenerator( gp );
        }
    }
    return eff;
}

/*
================
effSmokeSparks
================
*/
ccEffect *effSmokeSparks( float *p, float *r, float v, float s, int n )
{
    ccParticleGenerator *gp;
    ccEffect *eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    float x;

    for ( i = 0; i < n; i++ )
    {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD( ( rn << 8 ) & 0xfc00 );
        a[2] = DEG2RAD( ( rn & 0xf00 ) + 4096 );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, a );
        ccVu0ClearVector( a );
        a[1] = -1.0f;
        sceVu0ApplyMatrix( a, m, a );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, r );
        sceVu0ApplyMatrix( a, m, a );
        eff = effc->NewEffect( 126 );
        if ( eff )
        {
            eff->lifeTime = 60;
            sceVu0CopyVector( eff->pos, p );
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->scale, oneVector, s * x );
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->speed, a, v * x );
            eff->velocity = v * x;
            eff->rotSpeed[0] = ( rn >> 4 ) & 0xf000;
            eff->rotSpeed[2] = ( rn >> 8 ) & 0xf000;
            gp = new ccParticleGenerator( &particleGeneratorTbl[85], 0, 0, 0, 0 );
            gp->SyncPos( eff->pos );
            gp->pTexMod = 151;
            startParticleGenerator( gp );
        }
    }
    return eff;
}

/*
================
effSmokeLeaf
================
*/
#ifdef NON_MATCHING // 001d6a70 effSmokeLeaf__FPfPfffi OPEN: 26 of 205 words, register/schedule: p, r, i, rn, eff land in s3, s2, s0, s4, s1 where retail has s1, s0, s3, s2, s4; declaration order permuted (24 orders, best 23 words)
ccEffect *effSmokeLeaf( float *p, float *r, float v, float s, int n )
{
    ccParticleGenerator *gp;
    ccEffect *eff;
    ccEff *tex;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    float x;

    for ( i = 0; i < n; i++ )
    {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD( ( rn << 8 ) & 0xfc00 );
        a[2] = DEG2RAD( ( rn & 0xf00 ) + 4096 );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, a );
        ccVu0ClearVector( a );
        a[1] = -1.0f;
        sceVu0ApplyMatrix( a, m, a );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, r );
        sceVu0ApplyMatrix( a, m, a );
        eff = effc->NewEffect( 127 );
        if ( eff )
        {
            eff->lifeTime = 60;
            sceVu0CopyVector( eff->pos, p );
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->scale, oneVector, s * x );
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->speed, a, v * x );
            eff->velocity = v * x;
            tex = (ccEff *)eff->effPtr;
            tex->rotate = DEG2RAD( ( rand() >> 3 ) & 0xf100 );
            tex->SetFogSw( 1 );
            gp = new ccParticleGenerator( &particleGeneratorTbl[85], 0, 0, 0, 0 );
            gp->SyncPos( eff->pos );
            gp->pTexMod = 1;
            startParticleGenerator( gp );
        }
    }
    return eff;
}
#endif

/*
================
effSmokeElectric
================
*/
ccEffect *effSmokeElectric( float *p, float *r, float v, float s, int n )
{
    ccEffect *eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    float x;

    for ( i = 0; i < n; i++ )
    {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD( ( rn << 8 ) & 0xfc00 );
        a[2] = DEG2RAD( ( rn & 0xf00 ) + 4096 );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, a );
        ccVu0ClearVector( a );
        a[1] = -1.0f;
        sceVu0ApplyMatrix( a, m, a );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, r );
        sceVu0ApplyMatrix( a, m, a );
        eff = effc->NewEffect( 128 );
        if ( eff )
        {
            eff->lifeTime = 60;
            sceVu0CopyVector( eff->pos, p );
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->scale, oneVector, s * x );
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->speed, a, v * x );
            eff->velocity = v * x;
            eff->rotSpeed[0] = ( rn >> 4 ) & 0xf000;
            eff->rotSpeed[2] = ( rn >> 8 ) & 0xf000;
        }
    }
    return eff;
}

/*
================
effSmokeSmoke
================
*/
ccEffect *effSmokeSmoke( float *p, float *r, float v, float s, int n )
{
    ccParticleGenerator *gp;
    ccEffect *eff;
    float a[4];
    float m[4][4];
    int rn;
    int i;
    float x;

    for ( i = 0; i < n; i++ )
    {
        rn = rand() >> 3;
        a[0] = 0.0f;
        a[1] = DEG2RAD( ( rn << 8 ) & 0xfc00 );
        a[2] = DEG2RAD( ( rn & 0xf00 ) + 4096 );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, a );
        ccVu0ClearVector( a );
        a[1] = -1.0f;
        sceVu0ApplyMatrix( a, m, a );
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, r );
        sceVu0ApplyMatrix( a, m, a );
        eff = effc->NewEffect( 129 );
        if ( eff )
        {
            eff->lifeTime = 60;
            sceVu0CopyVector( eff->pos, p );
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->scale, oneVector, s * x );
            x = ( 100.0f - (float)( ( rn >> 8 ) % 50 ) ) / 100.0f;
            sceVu0ScaleVector( eff->speed, a, v * x );
            eff->velocity = v * x;
            eff->rotSpeed[0] = ( rn >> 4 ) & 0xf000;
            eff->rotSpeed[2] = ( rn >> 8 ) & 0xf000;
            gp = new ccParticleGenerator( &particleGeneratorTbl[85], 0, 0, 0, 0 );
            gp->SyncPos( eff->pos );
            gp->pTexMod = 31;
            startParticleGenerator( gp );
        }
    }
    return eff;
}

/*
================
effAbilityUp
================
*/
ccEffect *effAbilityUp( ccChar *tp, int ab )
{
    ccParticleGenerator *gp;
    ccEffect *eff;
    float p[4];

    eff = effc->NewEffect( -20 );
    if ( eff )
    {
        eff->targetPtr = tp;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
        eff->param = ab;
        gp = new ccParticleGenerator( &particleGeneratorTbl[212], 0, 0, 0, 0 );
        gp->SyncPos( CharPosPtr( tp ) );
        gp->pTexMod = tableAbilityUpS1[checkEffAbilityColor( ab )];
        startParticleGenerator( gp );
        gp = new ccParticleGenerator( &particleGeneratorTbl[213], 0, 0, 0, 0 );
        gp->SyncPos( CharPosPtr( tp ) );
        ccVu0ZeroVector( p );
        p[2] += 50.0f;
        sceVu0CopyVector( gp->offset, p );
        gp->pTexMod = tableAbilityUpS2[checkEffAbilityColor( ab )];
        startParticleGenerator( gp );
    }
    eff = effc->NewEffect( -21 );
    if ( eff )
    {
        eff->lifeTime = -1;
        eff->targetPtr = tp;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
        eff->param = ab;
    }
    return eff;
}

/*
================
effAbilityDown
================
*/
ccEffect *effAbilityDown( ccChar *tp, int ab )
{
    ccParticleGenerator *gp;
    ccEffect *eff;

    gp = new ccParticleGenerator( &particleGeneratorTbl[217], 0, 0, 0, 0 );
    gp->SyncPos( CharPosPtr( tp ) );
    gp->pTexMod = tableAbilityDownS1[checkEffAbilityColor( ab )];
    startParticleGenerator( gp );
    gp = new ccParticleGenerator( &particleGeneratorTbl[218], 0, 0, 0, 0 );
    gp->SyncPos( CharPosPtr( tp ) );
    gp->pTexMod = tableAbilityDownS2[checkEffAbilityColor( ab )];
    startParticleGenerator( gp );
    gp = new ccParticleGenerator( &particleGeneratorTbl[219], 0, 0, 0, 0 );
    gp->SyncPos( CharPosPtr( tp ) );
    gp->pTexMod = tableAbilityDownS2[checkEffAbilityColor( ab )];
    startParticleGenerator( gp );
    eff = effc->NewEffect( -22 );
    if ( eff )
    {
        eff->lifeTime = -1;
        eff->targetPtr = tp;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
        eff->param = ab;
    }
    return eff;
}

/*
================
checkEffAbilityColor
================
*/
int checkEffAbilityColor( int ab )
{
    int col = 6;

    switch ( ab )
    {
    case 29:
    case 13:
        col = 0;
        break;
    case 30:
    case 14:
    case 21:
        col = 1;
        break;
    case 31:
    case 15:
        col = 2;
        break;
    case 32:
    case 16:
    case 20:
        col = 3;
        break;
    case 33:
    case 17:
        col = 4;
        break;
    case 34:
    case 18:
    case 0:
    case 1:
    case 4:
    case 6:
        col = 5;
        break;
    }
    return col;
}

/*
================
effDrainCtrl
================
*/
#ifdef NON_MATCHING // 001d79f0 effDrainCtrl__FP6ccCharP6ccChariii OPEN: 10 of 146 words, register/schedule: type, time, num land in s3, s2, s5 where retail has s5, s3, s2 (the parameter rotation of effSkillTornadeObjPos); local declaration orders tried
ccEffect *effDrainCtrl( ccChar *ap, ccChar *bp, int type, int time, int num )
{
    ccEffect *eff;
    float tp[4];
    int en;

    eff = effc->NewEffect( -24 );
    if ( eff )
    {
        eff->param = type;
        eff->lifeTime = (int)(float)time;
        eff->flags = num;
        eff->targetPtr = ap;
        sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
        eff->temp[0].i = (int)bp;
        eff->temp[1].f = (float)num / (float)time;
    }
    switch ( type )
    {
    case 0:
        en = 154;
        break;
    case 1:
        en = 153;
        break;
    }
    eff = effc->NewEffect( en );
    if ( eff )
    {
        sceVu0CopyVector( tp, bp->pos );
        tp[2] += 0.5f * bp->base->height;
        sceVu0CopyVector( eff->offset, tp );
        eff->lifeTime = 50;
        eff->velocity = 10.0f;
        eff->temp[0].i = 0;
        ( (ccEff *)eff->effPtr )->SetRenderState( (CC_RENDER_STATE_TYPE)0, 0 );
        eff->layer = effSBL;
    }
    return eff;
}
#endif

/*
================
effDrain
================
*/
#ifdef NON_MATCHING // 001d7c40 effDrain__FP6ccCharP6ccCharii OPEN: 30 of 287 words, register/schedule: only register names differ (rn, i, eff, bp, ap land in s1, s2, s3, s5, s4 where retail has s0, s1, s2, s3, s4; en s0 where retail has s5); STALL
ccEffect *effDrain( ccChar *ap, ccChar *bp, int type, int num )
{
    ccParticleGenerator *gp;
    ccEffect *eff;
    float av[4];
    float bv[4];
    float p[4];
    float q[4];
    float mat[4][4];
    int rn;
    int i;
    int tn;
    int en;
    float f;
    float sc;

    switch ( type )
    {
    case 0:
        en = 132;
        tn = 104;
        sc = 3.0f;
        break;
    case 1:
        en = 133;
        tn = 118;
        sc = 3.0f;
        break;
    }
    for ( i = 0; i < num; i++ )
    {
        eff = effc->NewEffect( en );
        if ( eff )
        {
            eff->lifeTime = 240;
            eff->targetPtr = ap;
            sceVu0CopyVector( eff->posT, eff->targetPtr->pos );
            sceVu0CopyVector( av, ap->pos );
            av[2] += 0.5f * ap->base->height;
            sceVu0CopyVector( bv, bp->pos );
            bv[2] += 0.5f * bp->base->height;
            sceVu0CopyVector( eff->pos, bv );
            sceVu0SubVector( p, bv, av );
            normal2Angle( q, p );
            rn = rand() >> 3;
            ccVu0ZeroVector( p );
            f = DEG2RAD( rn & 0x1f00 );
            p[0] = sinf( f );
            p[1] = -1.0f * cosf( f );
            f = DEG2RAD( ( rn << 8 ) & 0xff00 );
            sceVu0UnitMatrix( mat );
            sceVu0RotMatrixY( mat, mat, f );
            sceVu0ApplyMatrix( p, mat, p );
            p[3] = 1.0f;
            sceVu0UnitMatrix( mat );
            sceVu0RotMatrixX( mat, mat, DEG2RAD( -8192 ) );
            sceVu0RotMatrixZ( mat, mat, q[2] );
            sceVu0ApplyMatrix( p, mat, p );
            p[3] = 1.0f;
            sceVu0Normalize( eff->rot, p );
            eff->velocity = 33.0f - 3.3f * (float)( rn % 101 ) / 100.0f;
            sceVu0ScaleVector( eff->speed, eff->rot, eff->velocity );
            eff->temp[0].s[0] = 2048;
            eff->temp[1].i = 1;
            ( (ccEff *)eff->effPtr )->tex.clutChunk = (ccClutChunk *)ccParticleAdrs( tn );
            ( (ccEff *)eff->effPtr )->scaleY = sc;
            ( (ccEff *)eff->effPtr )->scaleX = sc;
            eff->texAnmPat = eff->sn % ( (ccEff *)eff->effPtr )->patNum;
            gp = new ccParticleGenerator( &particleGeneratorTbl[type + 227], 0, 0, 0, 0 );
            if ( gp )
            {
                gp->syncSW = &eff->temp[1].i;
                gp->SyncPos( eff->pos );
                startParticleGenerator( gp );
            }
        }
    }
    return eff;
}
#endif

/*
================
effSkillBreakSE
================
*/
void effSkillBreakSE( float *pos, int attr )
{
    int id;

    id = -1;
    switch ( attr & 0xfc )
    {
    case 4:
        id = 65;
        break;
    case 8:
        id = 66;
        break;
    case 32:
        id = 67;
        break;
    case 64:
        id = 68;
        break;
    case 128:
        id = 69;
        break;
    case 16:
        id = 35;
        break;
    }
    if ( id >= 0 )
    {
        ccSeOn3D( id, pos );
    }
}

/*
================
effSBLockon
================
*/
#ifdef NON_MATCHING // 001d8190 effSBLockon__FPf OPEN: 8 of 47 words, register/schedule: p lands in s1 and eff in s0 where retail has s0 and s1 (effSBLockonMark and effSBStackNum, the same shape plus a SetRenderState call, match)
ccEffect *effSBLockon( float *p )
{
    ccEffect *eff;

    eff = effc->NewEffect( -26 );
    if ( eff )
    {
        eff->lifeTime = 80;
        sceVu0CopyVector( eff->pos, p );
    }
    return eff;
}
#endif

/*
================
effSBLockonMark
================
*/
ccEffect *effSBLockonMark( float *p )
{
    ccEffect *eff;

    eff = effc->NewEffect( 166 );
    if ( eff )
    {
        eff->lifeTime = 90;
        sceVu0CopyVector( eff->pos, p );
        ( (ccEff *)eff->effPtr )->SetRenderState( (CC_RENDER_STATE_TYPE)0, 0 );
        eff->layer = effSBL;
    }
    return eff;
}

/*
================
effSBStackNum
================
*/
ccEffect *effSBStackNum( float *p )
{
    ccEffect *eff;

    eff = effc->NewEffect( 167 );
    if ( eff )
    {
        eff->lifeTime = 60;
        sceVu0CopyVector( eff->pos, p );
        ( (ccEff *)eff->effPtr )->SetRenderState( (CC_RENDER_STATE_TYPE)0, 0 );
        eff->layer = effSBL;
    }
    return eff;
}

/*
================
effTCDrillMissile
================
*/
ccEffect *effTCDrillMissile( float *p, float *c, int size )
{
    ccEffect *eff;
    ccAnm *ap;
    float r[4];
    short ds;
    short dd;
    int i;
    int tcdMax = 5;
    float zd;
    float rd;
    float tcdRadius[3] = { 300.0f, 400.0f, 500.0f };

    sceVu0SubVector( r, c, p );
    r[2] = atan2f( r[1], r[0] );
    dd = RAD2DEG( r[2] );
    size = size % 3;
    for ( i = 0; i < tcdMax; i++ )
    {
        eff = effc->NewEffect( 168 );
        if ( eff )
        {
            ccVu0ZeroVector( r );
            ds = ( i << 16 ) / tcdMax;
            r[2] = DEG2RAD( dd + ds + 16384 );
            rd = DEG2RAD( dd + ds + 32768 );
            p[0] = tcdRadius[size] * cosf( rd );
            p[1] = tcdRadius[size] * sinf( rd );
            sceVu0AddVector( p, p, c );
            p[2] += 300.0f;
            p[3] = 1.0f;
            zd = p[2];
            p[2] = ccLandHitCheck( p, 0x20000001 );
            if ( zd == p[2] )
            {
                p[2] = zd - 300.0f;
            }
            p[2] += -96.5f;
            sceVu0CopyVector( eff->pos, p );
            sceVu0CopyVector( eff->posT, c );
            sceVu0CopyVector( eff->rot, r );
            eff->scale[3] = tcdRadius[size];
            eff->temp[3].i = ( eff->sn % 5 ) * 5 + 1;
            eff->param = RAD2DEG( rd );
            eff->zyxFlag = 0;
            ap = new ccAnm;
            ap->SetAnm( effTCDrillNut, 0 );
            ap->SetShadowSw( 1 );
            eff->temp[0].i = (int)ap;
            ap = new ccAnm;
            ap->SetAnm( effTCDrillAct, 0 );
            ap->SetShadowSw( 1 );
            eff->temp[1].i = (int)ap;
            eff->temp[2].i = i;
        }
    }
    return eff;
}

/*
================
ccEffect::MainStr
================
*/
#ifdef NON_MATCHING // 001d8810 MainStr__8ccEffectFv OPEN: 1 of 832 words, register/schedule: the id 2 zoom ramp's mul.s takes (sc - zoomStart) first in retail, cnt first here; uninit does not move it
void ccEffect::MainStr()
{
    S *s;
    ccAnm *anm;
    ccEff *tex;
    ccClump *clump;

    anm = 0;
    tex = 0;
    clump = 0;
    if ( id >= 0 )
    {
        switch ( effectStrTbl[id].type )
        {
        case 2:
        case 3:
        case 4:
        case 5:
            tex = (ccEff *)effPtr;
            break;
        case 1:
            anm = (ccAnm *)effPtr;
            break;
        case 0:
            clump = (ccClump *)effPtr;
            break;
        }
    }
    if ( endFlag == 1 )
    {
        status = 0;
        if ( anm )
        {
            delete anm;
        }
        if ( tex )
        {
            delete tex;
        }
        if ( clump )
        {
            delete clump;
        }
        effPtr = 0;
        return;
    }
    s = (S *)ccSpadAlloc( sizeof( S ) );
    s->tt = 1.0f;
    if ( posPtr )
    {
        sceVu0CopyVector( pos, *posPtr );
    }
    if ( rotPtr )
    {
        sceVu0CopyVector( rot, *rotPtr );
    }
    if ( linkPtr )
    {
        sceVu0CopyVector( pos, linkPtr->pos );
        sceVu0CopyVector( rot, linkPtr->rot );
    }
    switch ( id )
    {
    case 1:
    {
        float SXZ_S = 0.5f;
        float SXZ_E = 2.5f;
        float SY_S = 0.4f;
        float SY_E = 2.0f;
        int fadeOutTime = 8;

        scale[2] = scale[0] = SXZ_S + cnt * ( ( SXZ_E - SXZ_S ) / lifeTime );
        scale[1] = SY_S + cnt * ( ( SY_E - SY_S ) / lifeTime );
        FadeOut( fadeOutTime, lifeTime );
        break;
    }
    case 2:
    {
        float zoomStart = 0.1f;
        int fadeInTime = 10;
        int fadeOutTime = 5;
        float sc = 1.0f;

        if ( cnt < fadeInTime )
        {
            sc = zoomStart + ( sc - zoomStart ) * (float)cnt / fadeInTime;
            sceVu0ScaleVector( scale, oneVector, sc );
        }
        else if ( cnt == fadeInTime )
        {
            sceVu0CopyVector( scale, oneVector );
        }
        FadeInOut( fadeInTime, fadeOutTime, lifeTime );
        pos[2] += offset[2];
        break;
    }
    }
    if ( !pauseSW && anm )
    {
        anm->SetMatrix_PosRotZYXScale( pos, rot, scale );
        if ( anm->AnimateForward() )
        {
            endFlag = 1;
        }
    }
    if ( !pauseSW )
    {
        s->tRate = 1.0f;
        if ( anm && dispSW )
        {
            anm->localtp = transparency * s->tRate;
            anm->Draw();
        }
        if ( tex )
        {
            if ( dispSW )
            {
                sceVu0CopyVector( tex->pos, pos );
                tex->transparency = transparency * s->tRate;
                tex->Draw( texAnmPat );
            }
            switch ( effectStrTbl[id].type )
            {
            case 3:
                if ( ++texAnmPat >= tex->patNum )
                {
                    endFlag = 1;
                }
                break;
            case 4:
                if ( ++texAnmPat >= tex->patNum )
                {
                    texAnmPat = 0;
                }
                break;
            case 5:
                if ( ++texAnmPat >= tex->patNum )
                {
                    texAnmPat = tex->patNum - 1;
                }
                break;
            }
        }
        if ( clump && dispSW )
        {
            sceVu0CopyVector( s->tPos, pos );
            if ( zyxFlag )
            {
                clump->SetMatrix_PosRotZYXScale( s->tPos, rot, scale );
            }
            else
            {
                clump->SetMatrix_PosRotXYZScale( s->tPos, rot, scale );
            }
            clump->SetTransparency( transparency * s->tRate );
            clump->Draw();
        }
    }
    if ( !pauseSW && tex )
    {
        switch ( effectStrTbl[id].type )
        {
        case 3:
            if ( ++texAnmPat >= tex->patNum )
            {
                endFlag = 1;
            }
            break;
        case 4:
            if ( ++texAnmPat >= tex->patNum )
            {
                texAnmPat = 0;
            }
            break;
        case 5:
            if ( ++texAnmPat >= tex->patNum )
            {
                texAnmPat = tex->patNum - 1;
            }
            break;
        }
    }
    switch ( id )
    {
    case -1:
    {
        int i;
        int n;
        float f;
        float fc[4];
        float mat[4][4];
        ccParticle *p;

        if ( cnt < 2 )
        {
            for ( i = 0; i < 5; i++ )
            {
                p = ccParticleSetup( 102, pos, 12, 0, 0 );
                if ( p )
                {
                    p->strFlag = 1;
                    n = rand() >> 3;
                    ccVu0ZeroVector( fc );
                    f = DEG2RAD( n & 0x7c0 );
                    fc[0] = sinf( f );
                    fc[1] = -1.0f * cosf( f );
                    f = DEG2RAD( ( n >> 3 ) & 0xff00 );
                    sceVu0UnitMatrix( mat );
                    sceVu0RotMatrixY( mat, mat, f );
                    sceVu0ApplyMatrix( fc, mat, fc );
                    sceVu0Normalize( p->dirc, fc );
                    p->dirc[3] = 1.0f;
                    sceVu0UnitMatrix( mat );
                    sceVu0RotMatrixX( mat, mat, rot[0] );
                    sceVu0RotMatrixZ( mat, mat, rot[2] );
                    sceVu0ApplyMatrix( p->dirc, mat, p->dirc );
                    p->dirc[3] = 1.0f;
                    p->speed = 30.0f - 21.0f * ( ( rand() >> 3 ) % 101 ) / 100.0f;
                    sceVu0ScaleVector( p->velocity, p->dirc, p->speed );
                    p->fadeInD = 1024;
                    p->fadeOutD = 113;
                    p->gene = &hitPhotonDummyStrG;
                    p->layer = layer;
                }
            }
        }
        else
        {
            endFlag = 1;
        }
        break;
    }
    case 2:
    {
        int fadeInTime = 10;
        int fadeOutTime = 5;

        if ( cnt == fadeInTime )
        {
            speed[2] = ( 20.0f - offset[2] ) / (float)( lifeTime - fadeInTime - fadeOutTime );
        }
        if ( cnt < lifeTime - fadeOutTime )
        {
            offset[2] += speed[2];
        }
        rot[2] = DEG2RAD( RAD2DEG( rot[2] ) + 2048 );
        break;
    }
    case -2:
    {
        float p[4];
        ccParticleGenerator *gp;

        if ( cnt == 0 || cnt == 3 || cnt == 6 )
        {
            ccEffect *ep;
            ccLayer *lp;
            float oz;
            float v[4];

            lp = layer;
            oz = 20.0f + offset[2];
            ep = effcStr->NewEffectStr( 2, lp );
            if ( ep )
            {
                ep->lifeTime = 40;
                ep->posPtr = &pos;
                ep->offset[2] = oz;
                ccVu0ClearVector( v );
                sceVu0CopyVector( ep->scale, v );
                v[2] = DEG2RAD( rand() & 0x3f00 );
                sceVu0CopyVector( ep->rot, v );
            }
        }
        else if ( cnt == 10 )
        {
            sceVu0CopyVector( p, pos );
            p[2] += offset[2];
            gp = new ccParticleGenerator( &particleGeneratorTbl[82], 0, 0, 0, 0 );
            sceVu0CopyVector( gp->pos, p );
            gp->layer = layer;
            gp->strFlag = 1;
            startParticleGenerator( gp );
        }
        break;
    }
    }
    cnt++;
    if ( lifeTime != -1 )
    {
        if ( age++ > lifeTime )
        {
            endFlag = 1;
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
}
#endif

/*
================
effCheckAttributeGuardEntry
================
*/
int effCheckAttributeGuardEntry( ccChar *tp )
{
    int i;

    for ( i = 0; i < 20; i++ )
    {
        if ( effAttributeGuardEntry[i] == tp )
        {
            return i;
        }
    }
    return -1;
}

/*
================
effAddAttributeGuardEntry
================
*/
int effAddAttributeGuardEntry( ccChar *tp )
{
    int i;

    for ( i = 0; i < 20; i++ )
    {
        if ( effAttributeGuardEntry[i] == 0 )
        {
            effAttributeGuardEntry[i] = tp;
            return i;
        }
    }
    return -1;
}

/*
================
effDelAttributeGuardEntry
================
*/
int effDelAttributeGuardEntry( ccChar *tp )
{
    int i;

    for ( i = 0; i < 20; i++ )
    {
        if ( effAttributeGuardEntry[i] == tp )
        {
            effAttributeGuardEntry[i] = 0;
            return i;
        }
    }
    return -1;
}

// __sinit_effect.cpp: the compiler's static initializer for this unit's globals


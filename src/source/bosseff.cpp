// bosseff.cpp -- TODO: one-line purpose

#include "source/bosseff.h"
#include "source/bosscam.h"
#include "source/calc.h"
#include "source/effect2.h"
#include "source/efftblB.h"
#include "source/enesub.h"
#include "source/gamectrl.h"
#include "source/party.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// invented name: gives a coordinate a local matrix (retail inlines it, holding the coordinate across the copy)
static inline void ccSetCoordMatrix( ccCoord *coord, float ( *mat )[4] )
{
    sceVu0CopyMatrix( coord->matrix, mat );
    coord->matCalcSW = 1;
}

// the blur's destructor, expanded where the manager is destroyed
inline ccBossBlur::~ccBossBlur()
{
    delete m_defLayer;
    delete m_bs;
}

/*
================
ccSetModelAlphaBlend

Invented name: the alpha-blend setup retail inlines for an effect's model.
================
*/
static inline void ccSetModelAlphaBlend( ccModel *model )
{
    if ( model )
    {
        *(unsigned long *)&model->alpha = alphaBlendTbl[1];
        model->SetRenderState( S_ZWRITEENABLE, 0 );
        model->flag |= 0x20;
    }
}

/*
================
ccSetEffClut

Invented name: the palette assignment retail inlines for a sprite effect.
================
*/
static inline void ccSetEffClut( ccEff *eff, ccStream *ccsc, char const *name )
{
    eff->tex.clutChunk = (ccClutChunk *)ccsc->GetChunk( name );
}

/*
================
ccDupTable

Invented name: the allocate-and-copy retail inlines for a pointer table.
================
*/
static inline void ccDupTable( void **dst, void *src, int size )
{
    *dst = new char[size];
    memcpy( *dst, src, size );
}

/*
================
ccAnmSetAnm

Invented name: retail calls ccAnm::SetAnm through an inline that loads the animation before its arguments.
================
*/
static inline void ccAnmSetAnm( ccAnm *anm, ccStream *ccsc, char *name, unsigned int chgframe )
{
    anm->SetAnm( ccsc, name, chgframe );
}

/*
================
ccAnmSetTp

Invented name: the local-transparency store retail inlines for an animation.
================
*/
static inline void ccAnmSetTp( ccAnm *anm, float tp )
{
    anm->localtp = tp;
}

/*
================
ccCalcLaserVelocity

Invented name: the velocity of a speed v along the line from sp to ep, in the camera frame (retail inlines it in
the refrection laser's Draw, evaluating its arguments before the call's own work).
================
*/
static inline void ccCalcLaserVelocity( float *velocity, float *sp, float *ep, float v )
{
    float offset[4];
    float mat[4][4];
    float spP[4];
    float epP[4];

    ccTransPosW2P( spP, sp );
    ccTransPosW2P( epP, ep );
    sceVu0UnitMatrix( mat );
    ccVu0ClearVector( offset );
    offset[0] = v;
    sceVu0RotMatrixY( mat, mat, atan2f( spP[2] - epP[2], ccGetDist( spP, epP ) ) );
    sceVu0RotMatrixZ( mat, mat, ccGetDirc( spP, epP ) );
    sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
    sceVu0ApplyMatrix( velocity, mat, offset );
}

/*
================
ccBoss03BlurParamCB
================
*/
void ccBoss03BlurParamCB( float *s, float *r, unsigned int *abgr )
{
    static float blurRad = 0.0f;

    blurRad += 0.10471976f;
    if ( blurRad > fPI )
    {
        blurRad -= 6.2831855f;
    }
    *s = sinf( blurRad ) * 0.01f + 1.0f;
    *r = sinf( blurRad ) / 1800.0f * fPI;
    *abgr = 0x48808080;
}

/*
================
ccBossBlur::Main
================
*/
void ccBossBlur::Main()
{
    int scaleEnd;
    int rotEnd;

    if ( m_exit == 0 )
    {
        if ( m_func && m_enabled )
        {
            m_func( &m_scale, &m_rot, &m_abgr );
        }
        if ( m_enabled == 0 )
        {
            scaleEnd = 0;
            rotEnd = 0;
            if ( m_endScale < 1.0f )
            {
                m_scale += ( 1.0f - m_endScale ) / 30.0f;
                if ( m_scale > 1.0f )
                {
                    m_scale = 1.0f;
                    scaleEnd = 1;
                }
            }
            else
            {
                m_scale -= ( m_endScale - 1.0f ) / 30.0f;
                if ( m_scale < 1.0f )
                {
                    m_scale = 1.0f;
                    scaleEnd = 1;
                }
            }
            m_rot += -m_endRot / 30.0f;
            if ( m_endRot < 0.0f && m_rot > 0.0f )
            {
                m_rot = 0.0f;
                rotEnd = 1;
            }
            else if ( m_endRot > 0.0f && m_rot < 0.0f )
            {
                m_rot = 0.0f;
                rotEnd = 1;
            }
            if ( scaleEnd && rotEnd )
            {
                m_exit = 1;
            }
        }
        m_bs->SetReflex( m_scale, m_rot, m_abgr );
        m_bs->MakePacket( m_setLayer );
    }
}

/*
================
ccThBossEffectDelete
================
*/
void ccThBossEffectDelete( void *t )
{
    delete (ccBossEffManager *)t;
    _g_bossEffManager = 0;
}

/*
================
ccThBossEffect
================
*/
#ifdef NON_MATCHING // 00461410 ccThBossEffect__FPv OPEN: 5 of 30 words, register/schedule: retail loads _g_bossEffManager into v1 before the func address and stores tmng last
void ccThBossEffect( void *data )
{
    ccTscb *tsm;

    tsm = (ccTscb *)data;
    _g_bossEffManager = new ccBossEffManager;
    tsm->name = "BOSS EFFECT";
    tsm->func = ccThBossEffectDelete;
    tsm->tmng = _g_bossEffManager;
    while ( 1 )
    {
        tsm->Breath( 1 );
        _g_bossEffManager->Draw();
    }
}
#endif

/*
================
ccGetBossEffAdrs
================
*/
ccIBossEff *ccGetBossEffAdrs( int n )
{
    return _g_bossEffManager->m_effTbl[n];
}

/*
================
ccBossEffManager::ccBossEffManager
================
*/
#ifdef NON_MATCHING // 004614b0 __ct__16ccBossEffManagerFv OPEN: 5 of 99 words, register/schedule: retail stores m_defLayer in both arms of the null test (v0 for the zero case)
ccBossEffManager::ccBossEffManager()
{
    int i;

    m_blur.m_defLayer = new ccLayer;
    m_blur.m_defLayer->Init( 200, sysLayer.view );
    if ( m_blur.m_defLayer == 0 )
    {
        m_blur.m_setLayer = 0;
    }
    else
    {
        m_blur.m_setLayer = m_blur.m_defLayer;
    }
    m_blur.m_bs = new ccBufferSampling;
    m_blur.m_scale = 1.01f;
    m_blur.m_rot = 0.0f;
    m_blur.m_abgr = 0x40808080;
    m_blur.m_func = 0;
    m_blur.m_enabled = 0;
    m_blur.m_endScale = m_blur.m_scale;
    m_blur.m_endRot = m_blur.m_rot;
    m_blur.m_endAbgr = m_blur.m_abgr;
    m_bInitialized = 0;
    for ( i = 0; i < 1024; i++ )
    {
        m_effTbl[i] = 0;
    }
    m_cinema = 0;
    m_cinema = new ccBossEffCinemaFade( 0 );
    Init();
}
#endif

/*
================
ccBossEffManager::~ccBossEffManager
================
*/
ccBossEffManager::~ccBossEffManager()
{
    Release();
    delete m_cinema;
}

/*
================
ccBossEffManager::Init
================
*/
void ccBossEffManager::Init()
{
    int i;

    Release();
    m_bInitialized = 1;
    for ( i = 0; i < 1024; i++ )
    {
        m_effTbl[i] = 0;
    }
}

/*
================
ccBossEffManager::Draw
================
*/
void ccBossEffManager::Draw()
{
    ccIBossEff *eff;
    int i;
    ccIBossEff * *tbl;

    tbl = m_effTbl;
    worldman->SetActiveLayer( 3 );
    for ( i = 0; i < 1024; i++ )
    {
        eff = tbl[i];
        if ( eff )
        {
            if ( !eff->m_bEnabled )
            {
                delete eff;
                tbl[i] = 0;
            }
            else
            {
                eff->Draw();
            }
        }
    }
    worldman->SetActiveLayer( 5 );
    m_blur.Main();
    m_cinema->Draw();
}

/*
================
ccBossEffManager::OnCinemaMode
================
*/
void ccBossEffManager::OnCinemaMode( int skillID )
{
    int mode;

    mode = m_cinema->CineMode;
    if ( mode != 2 && mode != 3 && mode != 1 && !checkPartyAnnihilation() && !compulsionGameOver )
    {
        m_cinema->CinemaOn( skillID );
    }
}

/*
================
ccBossEffManager::OffCinemaMode
================
*/
void ccBossEffManager::OffCinemaMode()
{
    int mode;

    mode = m_cinema->CineMode;
    if ( mode != 4 && mode != 5 && mode != 0 )
    {
        m_cinema->CinemaOff();
    }
}

/*
================
ccBossEffManager::Release
================
*/
void ccBossEffManager::Release()
{
    if ( m_bInitialized == 1 )
    {
        DeleteAllEffects();
    }
    m_bInitialized = 0;
}

/*
================
ccBossEffManager::DeleteAllEffects
================
*/
void ccBossEffManager::DeleteAllEffects()
{
    int i;
    ccIBossEff * *tbl;

    tbl = m_effTbl;
    for ( i = 0; i < 1024; i++ )
    {
        if ( tbl[i] )
        {
            delete tbl[i];
        }
        tbl[i] = 0;
    }
}

/*
================
ccBossEffManager::IsEnabledEffect
================
*/
unsigned char ccBossEffManager::IsEnabledEffect( ccIBossEff *eff )
{
    if ( !eff )
    {
        return 0;
    }
    if ( IsValidAdrs( eff ) && eff->m_bEnabled )
    {
        return 1;
    }
    return 0;
}

/*
================
ccBossEffManager::IsValidAdrs
================
*/
unsigned char ccBossEffManager::IsValidAdrs( ccIBossEff *eff )
{
    int i;
    ccIBossEff * *tbl;

    tbl = m_effTbl;
    if ( !eff )
    {
        return 0;
    }
    for ( i = 0; i < 1024; i++ )
    {
        if ( tbl[i] == eff )
        {
            return 1;
        }
    }
    return 0;
}

/*
================
ccEffSamonRing::~ccEffSamonRing
================
*/
ccEffSamonRing::~ccEffSamonRing()
{
    delete EffCmp;
}

/*
================
ccEffSamonRing::SetModel
================
*/
void ccEffSamonRing::SetModel( int Mode )
{
    switch ( Mode )
    {
    case 32:
    case 161:
        CMPSTR = "CMP_x030";
        CLUT = "CLT_x030";
        CLUTSTR = "CLT_x030";
        break;
    case 162:
        CMPSTR = "CMP_x030";
        CLUT = "CLT_x030";
        CLUTSTR = "CLT_x030c1";
        break;
    case 163:
        CMPSTR = "CMP_x030";
        CLUT = "CLT_x030";
        CLUTSTR = "CLT_x030c2";
        break;
    case 164:
        CMPSTR = "CMP_x030";
        CLUT = "CLT_x030";
        CLUTSTR = "CLT_x030c3";
        break;
    case 165:
        CMPSTR = "CMP_x030";
        CLUT = "CLT_x030";
        CLUTSTR = "CLT_x030c4";
        break;
    case 166:
        CMPSTR = "CMP_x030";
        CLUT = "CLT_x030";
        CLUTSTR = "CLT_x030c5";
        break;
    case 167:
        CMPSTR = "CMP_x030";
        CLUT = "CLT_x030";
        CLUTSTR = "CLT_x030c6";
        break;
    case 33:
    case 168:
        CMPSTR = "CMP_x031";
        CLUT = "CLT_x031";
        CLUTSTR = "CLT_x031";
        break;
    case 169:
        CMPSTR = "CMP_x031";
        CLUT = "CLT_x031";
        CLUTSTR = "CLT_x031c1";
        break;
    case 170:
        CMPSTR = "CMP_x031";
        CLUT = "CLT_x031";
        CLUTSTR = "CLT_x031c2";
        break;
    case 171:
        CMPSTR = "CMP_x031";
        CLUT = "CLT_x031";
        CLUTSTR = "CLT_x031c3";
        break;
    case 172:
        CMPSTR = "CMP_x031";
        CLUT = "CLT_x031";
        CLUTSTR = "CLT_x031c4";
        break;
    case 173:
        CMPSTR = "CMP_x031";
        CLUT = "CLT_x031";
        CLUTSTR = "CLT_x031c5";
        break;
    case 174:
        CMPSTR = "CMP_x031";
        CLUT = "CLT_x031";
        CLUTSTR = "CLT_x031c6";
        break;
    case 34:
        CMPSTR = "CMP_x032";
        break;
    case 35:
    case 175:
        CMPSTR = "CMP_x033";
        CLUT = "CLT_x033";
        CLUTSTR = "CLT_x033";
        break;
    case 176:
        CMPSTR = "CMP_x033";
        CLUT = "CLT_x033";
        CLUTSTR = "CLT_x033c1";
        break;
    case 177:
        CMPSTR = "CMP_x033";
        CLUT = "CLT_x033";
        CLUTSTR = "CLT_x033c2";
        break;
    case 178:
        CMPSTR = "CMP_x033";
        CLUT = "CLT_x033";
        CLUTSTR = "CLT_x033c3";
        break;
    case 179:
        CMPSTR = "CMP_x033";
        CLUT = "CLT_x033";
        CLUTSTR = "CLT_x033c4";
        break;
    case 180:
        CMPSTR = "CMP_x033";
        CLUT = "CLT_x033";
        CLUTSTR = "CLT_x033c5";
        break;
    case 181:
        CMPSTR = "CMP_x033";
        CLUT = "CLT_x033";
        CLUTSTR = "CLT_x033c6";
        break;
    case 42:
    case 190:
        CMPSTR = "CMP_x037";
        CLUT = "CLT_x037";
        CLUTSTR = "CLT_x037";
        break;
    case 191:
        CMPSTR = "CMP_x037";
        CLUT = "CLT_x037";
        CLUTSTR = "CLT_x037c1";
        break;
    case 192:
        CMPSTR = "CMP_x037";
        CLUT = "CLT_x037";
        CLUTSTR = "CLT_x037c2";
        break;
    case 193:
        CMPSTR = "CMP_x037";
        CLUT = "CLT_x037";
        CLUTSTR = "CLT_x037c3";
        break;
    case 194:
        CMPSTR = "CMP_x037";
        CLUT = "CLT_x037";
        CLUTSTR = "CLT_x037c4";
        break;
    case 195:
        CMPSTR = "CMP_x037";
        CLUT = "CLT_x037";
        CLUTSTR = "CLT_x037c5";
        break;
    case 196:
        CMPSTR = "CMP_x037";
        CLUT = "CLT_x037";
        CLUTSTR = "CLT_x037c6";
        break;
    case 43:
    case 197:
        CMPSTR = "CMP_x038";
        CLUT = "CLT_x003";
        CLUTSTR = "CLT_x003";
        break;
    case 198:
        CMPSTR = "CMP_x038";
        CLUT = "CLT_x003";
        CLUTSTR = "CLT_x003c1";
        break;
    case 199:
        CMPSTR = "CMP_x038";
        CLUT = "CLT_x003";
        CLUTSTR = "CLT_x003c2";
        break;
    case 200:
        CMPSTR = "CMP_x038";
        CLUT = "CLT_x003";
        CLUTSTR = "CLT_x003c3";
        break;
    case 201:
        CMPSTR = "CMP_x038";
        CLUT = "CLT_x003";
        CLUTSTR = "CLT_x003c4";
        break;
    case 202:
        CMPSTR = "CMP_x038";
        CLUT = "CLT_x003";
        CLUTSTR = "CLT_x003c5";
        break;
    case 203:
        CMPSTR = "CMP_x038";
        CLUT = "CLT_x003";
        CLUTSTR = "CLT_x003c6";
        break;
    }
    CCSSTR = "particle";
    if ( ( Mode >= 161 && Mode <= 167 ) || ( Mode >= 175 && Mode <= 181 ) || ( Mode >= 190 && Mode <= 196 ) || ( Mode >= 197 && Mode <= 203 ) )
    {
        CCSSTR = "xeffect";
    }
}

/*
================
ccEffSamonRing::ccEffSamonRing
================
*/
#ifdef NON_MATCHING // 00462430 __ct__14ccEffSamonRingFPfPfPfi
ccEffSamonRing::ccEffSamonRing( float *VP, float *VR, float *VS, int Mode )
{
    ccClutChunk *old;
    ccClutChunk *tempChunk;
    int ClutFlg;

    EnyFlg = 0;
    Flg = 0;
    Transparency = 1.0f;
    Tpoint = 0.05f;
    CLUTSTR = 0;
    SetModel( Mode );
    Effccsc = ccStream::GetCCSAdrs( CCSSTR );
    EffCmp = new ccClump( (ccClumpChunk *)Effccsc->GetChunk( CMPSTR ) );
    if ( CLUTSTR )
    {
        EffCmp->Duplicate( 0x2000 );
        tempChunk = (ccClutChunk *)Effccsc->GetChunk( CLUTSTR );
        old = (ccClutChunk *)Effccsc->GetChunk( CLUT );
        EffCmp->ChangeClut( tempChunk, old );
    }
    sceVu0CopyVector( Pos, VP );
    sceVu0CopyVector( Rot, VR );
    sceVu0CopyVector( Scale, VS );
    Spoint[0] = Spoint[1] = Spoint[2] = Spoint[3] = 0.5f;
    m_bEnabled = 1;
}
#endif

/*
================
ccEffSamonRing::Draw
================
*/
#ifdef NON_MATCHING // 00462660 Draw__14ccEffSamonRingFv
void ccEffSamonRing::Draw()
{
    if ( EnyFlg == 0 )
    {
        EffCmp->SetMatrix_PosRotXYZScale( Pos, Rot, Scale );
    }
    else
    {
        Scale[0] += Spoint[0];
        Scale[1] += Spoint[1];
        Scale[2] += Spoint[2];
        EffCmp->SetMatrix_PosRotXYZScale( Pos, Rot, Scale );
        EffCmp->SetTransparency( Transparency );
        Transparency -= Tpoint;
    }
    if ( Transparency < 0.0f )
    {
        m_bEnabled = 0;
    }
    EffCmp->Draw();
}
#endif

/*
================
ccEffSamonRing::BurstScale
================
*/
#ifdef NON_MATCHING // 00462750 BurstScale__14ccEffSamonRingFPf
inline void ccEffSamonRing::BurstScale( float *scale )
{
    sceVu0CopyVector( Spoint, scale );
}
#endif

/*
================
ccEffSamonRing::BurstTransparency
================
*/
void ccEffSamonRing::BurstTransparency( float trans )
{
    Tpoint = trans;
}

/*
================
ccEffSamonRing::SetPosRot
================
*/
void ccEffSamonRing::SetPosRot( float *pos, float *rot )
{
    sceVu0CopyVector( Rot, rot );
    sceVu0CopyVector( Pos, pos );
}

/*
================
ccBossEffIceMissile::~ccBossEffIceMissile
================
*/
ccBossEffIceMissile::~ccBossEffIceMissile()
{
    if ( EffCmp )
    {
        delete EffCmp;
    }
    if ( EffEobj )
    {
        delete EffEobj;
    }
    if ( EffAnm )
    {
        delete EffAnm;
    }
    if ( EffAnm2 )
    {
        delete EffAnm2;
    }
}

/*
================
ccBossEffIceMissile::ccBossEffIceMissile
================
*/
ccBossEffIceMissile::ccBossEffIceMissile( float (*vec)[4], int ModelFlg, int (*func)(float *, int), ccBossCam *Cam )
{
    char *CMPSTR;
    ccClutChunk *clut;
    ccObj *obj;
    int i;

    t = 0.0f;
    EnyFlg = 0;
    NO = ModelFlg;
    m_cbFunc = func;
    EffEobj = 0;
    EffAnm = 0;
    EffAnm2 = 0;
    Transparency = 1.0f;
    bossCam = Cam;
    ccVu0ClearVector( Scale );
    ccVu0ClearVector( Rot );
    sceVu0CopyVector( Vec1, vec[0] );
    sceVu0CopyVector( Vec2, vec[1] );
    sceVu0CopyVector( Vec3, vec[2] );
    sceVu0CopyVector( Vec4, vec[3] );
    CMPSTR = "CMP_x202a";
    Effccsc = ccStream::GetCCSAdrs( "particle" );
    EffCmp = new ccClump( (ccClumpChunk *)Effccsc->GetChunk( CMPSTR ) );
    char *nameTbl[4] = { "OBJ_x048", "OBJ_x049", "OBJ_x050", "OBJ_x051" };
    char *cltTbl[4] = { "CLT_x048", "CLT_x049", "CLT_x050", "CLT_x051" };
    char buff[32];
    if ( NO == 1 )
    {
        EffAnm2 = new ccAnm;
        EffAnm2->SetAnm( Effccsc, "ANM_x305", 0 );
        for ( i = 0; i < 4; i++ )
        {
            obj = (ccObj *)EffAnm2->GetLight( nameTbl[i] );
            strcpy( buff, cltTbl[i] );
            strcat( buff, "c1" );
            clut = (ccClutChunk *)Effccsc->GetChunkAdrsF( buff, 0 );
            obj->Duplicate( 0x2000 );
            if ( obj->model )
            {
                obj->model->ChangeClut( clut, (ccClutChunk *)0 );
            }
        }
        Effccsc = ccStream::GetCCSAdrs( "xeffect" );
        EffAnm = new ccAnm;
        EffAnm->SetAnm( Effccsc, "ANM_ex31lhit", 0 );
    }
    m_bEnabled = 1;
    sceVu0CopyVector( Pos, Vec1 );
    Pgp = new ccParticleGenerator( MissileSmokeGenerator, MissileSmokeForceField, 0, 0, 0 );
    Pgp->SyncPos( Pos );
    Pgp->SyncRot( Rot );
    if ( Pgp )
    {
        Pgp->distSW = 0;
    }
    startParticleGenerator( Pgp );
    ccVu0ClearVector( QuakeVector );
    QuakeVector[0] = 10.0f;
    QuakeVector[1] = 10.0f;
    QuakeVector[2] = 10.0f;
}

/*
================
ccBossEffIceMissile::Draw
================
*/
#ifdef NON_MATCHING // 00462d00 Draw__19ccBossEffIceMissileFv OPEN: 4 of 434 words, register/schedule: the clamp loop counter no lives in a0 where retail keeps it in a2
void ccBossEffIceMissile::Draw()
{
    float PosP[4];
    float TPosP[4];
    float tempRot[4];
    float tempScale[4];
    float tempScale2[4];
    float Spoint;
    float Tpoint;
    int no;
    ccParticleGenerator *gp;
    ccParticleGenerator *gp2;
    ccParticleGenerator *gp3;

    Spoint = 1.0f;
    Tpoint = 0.02f;
    ccVu0ClearVector( PosP );
    ccVu0ClearVector( TPosP );
    ccVu0ClearVector( tempRot );
    ccVu0ClearVector( tempScale );
    ccVu0ClearVector( tempScale2 );
    if ( 0.0f == t )
    {
        ccSeOn3DNote( 0x39, Pos, 0x3c );
    }
    if ( NO == 1 && 0.0f == t )
    {
        ccSeOn3DNote( 0x3d, Pos, 0x41 );
    }
    if ( !EnyFlg )
    {
        Spline();
        ccTransPosW2P( PosP, Pos );
        ccTransPosW2P( TPosP, Vec4 );
        Rot[2] = ccGetDirc( PosP, TPosP );
        tempScale[0] = 3.0f;
        tempScale[1] = 3.0f;
        tempScale[2] = 3.0f;
        EffCmp->SetMatrix_PosRotXYZScale( Pos, Rot, tempScale );
        EffCmp->Draw();
    }
    else
    {
        Scale[0] += Spoint;
        Scale[1] += Spoint;
        Scale[2] += Spoint;
        tempRot[0] = 5.0f;
        tempRot[1] = 5.0f;
        tempRot[2] = 5.0f;
        for ( no = 0; no < 3; no++ )
        {
            if ( Scale[no] > 100.0f )
            {
                Scale[no] = 100.0f;
            }
        }
        Transparency -= Tpoint;
        if ( NO == 1 )
        {
            tempScale[0] = 2.5f;
            tempScale[1] = 2.5f;
            tempScale[2] = 2.5f;
            if ( EffEobj )
            {
                EffEobj->SetMatrix_PosRotZYXScale( Pos, Rot, Scale );
            }
            if ( EffEobj )
            {
                EffEobj->SetTransparency( Transparency );
            }
            Transparency -= Tpoint;
            EffAnm->SetMatrix_PosRotZYXScale( Pos, Rot, tempRot );
            EffAnm->Animate();
            EffAnm2->SetMatrix_PosRotZYXScale( Pos, Rot, tempScale );
            EffAnm2->Animate();
            EffAnm->Draw();
            EffAnm2->Draw();
        }
    }
    if ( t > 0.984 && !EnyFlg )
    {
        Pgp->ParticleKill();
        ccVu0ClearVector( Rot );
        EnyFlg = 1;
        if ( NO == 1 )
        {
            gp = new ccParticleGenerator( &BurstSmokeGenerator[0], &BurstSmokeForceField[0], 0, 0, 0 );
            sceVu0CopyVector( gp->pos, Pos );
            sceVu0CopyVector( gp->offset, offset );
            if ( gp )
            {
                gp->distSW = 0;
            }
            startParticleGenerator( gp );
            gp2 = new ccParticleGenerator( &BurstSmokeGenerator[0], &BurstSmokeForceField[0], 0, 0, 0 );
            sceVu0CopyVector( offset, Pos );
            offset[2] += 50.0f;
            sceVu0CopyVector( gp2->pos, offset );
            if ( gp2 )
            {
                gp2->distSW = 0;
            }
            startParticleGenerator( gp2 );
            gp3 = new ccParticleGenerator( &BurstSmokeGenerator[5], &BurstSmokeForceField[4], &BurstSmokeForceField[0], &BurstSmokeForceField[9], 0 );
            offset[2] += 150.0f;
            sceVu0CopyVector( gp3->pos, offset );
            if ( gp3 )
            {
                gp3->distSW = 0;
            }
            startParticleGenerator( gp3 );
            Rot[0] = -1.5707964f;
            effIceRock( Pos, Rot, 50.0f, 1.0f, 20 );
            effIceRock( Pos, Rot, 100.0f, 0.5f, 20 );
            ccSeOn3DNote( 0x23, Pos, 0x3c );
            ccSeOn3DNote( 0x42, Pos, 0x3c );
            ccSeOn3DNote( 0x42, Pos, 0x32 );
            ccSeOn3DNote( 0x23, Pos, 0x34 );
            ccEnemyEffDust( Pos, 10, 5.0f );
            ccVu0ClearVector( Rot );
        }
    }
    if ( EnyFlg && bossCam )
    {
        bossCam->QuakeCam( QuakeVector );
    }
    if ( Transparency < 0.0f )
    {
        if ( m_cbFunc )
        {
            if ( m_cbFunc( Pos, 5 ) )
            {
                m_bEnabled = 0;
            }
        }
        else
        {
            m_bEnabled = 0;
        }
    }
    t += 0.02f;
    if ( t > 0.35 )
    {
        t += 0.005f;
    }
}
#endif

/*
================
ccBossEffIceMissile::Spline
================
*/
void ccBossEffIceMissile::Spline()
{
    float T;
    float b1;
    float b2;
    float b3;
    float b4;

    T = 1.0f - t;
    b1 = T * T * T;
    b2 = t * ( 3.0f * T * T );
    b3 = t * ( 3.0f * T * t );
    b4 = t * t * t;
    Pos[0] = Vec1[0] * b1 + Vec2[0] * b2 + Vec3[0] * b3 + Vec4[0] * b4;
    Pos[1] = Vec1[1] * b1 + Vec2[1] * b2 + Vec3[1] * b3 + Vec4[1] * b4;
    Pos[2] = Vec1[2] * b1 + Vec2[2] * b2 + Vec3[2] * b3 + Vec4[2] * b4;
    Pos[3] = 1.0f;
}

/*
================
ccBossEffLightningMissile::~ccBossEffLightningMissile
================
*/
ccBossEffLightningMissile::~ccBossEffLightningMissile()
{
    if ( EffCmp )
    {
        delete EffCmp;
    }
    if ( EffEobj )
    {
        delete EffEobj;
    }
    if ( EffAnm )
    {
        delete EffAnm;
    }
}

/*
================
ccBossEffLightningMissile::ccBossEffLightningMissile
================
*/
ccBossEffLightningMissile::ccBossEffLightningMissile( float (*vec)[4], int ModelFlg, int (*func)(float *, int), ccBossCam *Cam )
{
    char *ANMSTR = 0; // the debug info records it; nothing reads it
    char *CMPSTR;

    t = 0.0f;
    EnyFlg = 0;
    Enyint = 0;
    NO = ModelFlg;
    m_cbFunc = func;
    EffCmp = 0;
    EffEobj = 0;
    EffAnm = 0;
    Transparency = 1.0f;
    bossCam = Cam;
    ccVu0ClearVector( Scale );
    ccVu0ClearVector( Rot );
    Rot[0] = PI / 2.0f;
    sceVu0CopyVector( Vec1, vec[0] );
    sceVu0CopyVector( Vec2, vec[1] );
    sceVu0CopyVector( Vec3, vec[2] );
    sceVu0CopyVector( Vec4, vec[3] );
    CMPSTR = "CMP_x500";
    Effccsc = ccStream::GetCCSAdrs( "particle" );
    EffCmp = new ccClump( (ccClumpChunk *)Effccsc->GetChunk( CMPSTR ) );
    m_bEnabled = 1;
    sceVu0CopyVector( Pos, Vec1 );
    Pgp = 0;
    Pgp = new ccParticleGenerator( &MissileSmokeGenerator[1], &MissileSmokeForceField[12], 0, 0, 0 );
    Pgp->SyncPos( Pos );
    Pgp->SyncRot( Rot );
    Pgp->SetDistSW( 0 );
    Pgp2 = new ccParticleGenerator( &MissileSmokeGenerator[2], &MissileSmokeForceField[1], 0, 0, 0 );
    Pgp2->SyncPos( Pos );
    Pgp2->SyncRot( Rot );
    if ( Pgp2 )
    {
        Pgp2->distSW = 0;
    }
    if ( Pgp )
    {
        startParticleGenerator( Pgp );
    }
    startParticleGenerator( Pgp2 );
    ccVu0ClearVector( QuakeVector );
    QuakeVector[0] = 10.0f;
    QuakeVector[1] = 10.0f;
    QuakeVector[2] = 10.0f;
}

/*
================
ccBossEffLightningMissile::Draw
================
*/
void ccBossEffLightningMissile::Draw()
{
    ccParticleGenerator *gp3;
    ccParticleGenerator *gp2;
    ccParticleGenerator *gp;
    float Tpoint;
    float Spoint; // the debug info records it; nothing uses it
    float PosP[4];
    float TPosP[4];
    float tempRot[4];
    float Tscale[4];

    Tpoint = 0.015f;
    ccVu0ClearVector( PosP );
    ccVu0ClearVector( TPosP );
    ccVu0ClearVector( tempRot );
    ccVu0ClearVector( Tscale );
    Tscale[0] = 3.0f;
    Tscale[1] = 3.0f;
    Tscale[2] = 3.0f;
    if ( 0.0f == t )
    {
        ccSeOn3DNote( 0x39, Pos, 0x3c );
    }
    if ( !EnyFlg )
    {
        Spline();
        ccTransPosW2P( PosP, Pos );
        ccTransPosW2P( TPosP, Vec4 );
        Rot[0] = ccGetDirc( PosP, TPosP );
        EffCmp->SetTransparency( 0.5f );
        EffCmp->SetMatrix_PosRotXYZScale( Pos, Rot, Tscale );
        EffCmp->Draw();
    }
    if ( t > 0.984 && !EnyFlg )
    {
        if ( Pgp )
        {
            Pgp->ParticleKill();
        }
        Pgp2->ParticleKill();
        ccVu0ClearVector( Rot );
        EnyFlg = 1;
        if ( NO == 1 )
        {
            ccBossEffWaveShockCreate( Pos, tempRot, 1.0f );
            gp = new ccParticleGenerator( &BurstSmokeGenerator[1], &BurstSmokeForceField[1], 0, 0, 0 );
            sceVu0CopyVector( gp->pos, Pos );
            sceVu0CopyVector( gp->offset, offset );
            if ( gp )
            {
                gp->SetDistSW( 0 );
            }
            startParticleGenerator( gp );
            gp2 = new ccParticleGenerator( &BurstSmokeGenerator[6], &BurstSmokeForceField[5], 0, 0, 0 );
            sceVu0CopyVector( gp2->pos, Pos );
            sceVu0CopyVector( offset, Pos );
            sceVu0CopyVector( gp2->offset, offset );
            if ( gp2 )
            {
                gp2->SetDistSW( 0 );
            }
            startParticleGenerator( gp2 );
            gp3 = new ccParticleGenerator( &BurstSmokeGenerator[13], &BurstSmokeForceField[9], 0, 0, 0 );
            sceVu0CopyVector( gp3->pos, Pos );
            if ( gp3 )
            {
                gp3->SetDistSW( 0 );
            }
            startParticleGenerator( gp3 );
            ccSeOn3DNote( 0x23, Pos, 0x35 );
            ccSeOn3DNote( 0x44, Pos, 0x3c );
        }
    }
    if ( EnyFlg )
    {
        Enyint++;
        if ( bossCam )
        {
            bossCam->QuakeCam( QuakeVector );
        }
    }
    if ( Enyint > 20 )
    {
        if ( m_cbFunc )
        {
            if ( m_cbFunc( Pos, 6 ) )
            {
                m_bEnabled = 0;
            }
        }
        else
        {
            m_bEnabled = 0;
        }
    }
    t += Tpoint;
}

/*
================
ccBossEffLightningMissile::Spline
================
*/
void ccBossEffLightningMissile::Spline()
{
    float T;
    float b1;
    float b2;
    float b3;
    float b4;

    T = 1.0f - t;
    b1 = T * T * T;
    b2 = t * ( 3.0f * T * T );
    b3 = t * ( 3.0f * T * t );
    b4 = t * t * t;
    Pos[0] = Vec1[0] * b1 + Vec2[0] * b2 + Vec3[0] * b3 + Vec4[0] * b4;
    Pos[1] = Vec1[1] * b1 + Vec2[1] * b2 + Vec3[1] * b3 + Vec4[1] * b4;
    Pos[2] = Vec1[2] * b1 + Vec2[2] * b2 + Vec3[2] * b3 + Vec4[2] * b4;
    Pos[3] = 1.0f;
}

/*
================
ccBossEffExplode::ccBossEffExplode
================
*/
ccBossEffExplode::ccBossEffExplode( float *p )
{
    ccStream *ccsc;
    float offset[4];
    ccParticleGenerator *gp;
    ccParticleGenerator *gp2;

    ccsc = ccStream::GetCCSAdrs( "xeffect" );
    sceVu0CopyVector( pos, p );
    anm = new ccAnm;
    anm->SetAnm( ccsc, "ANM_ex31lhit", 0 );
    m_bEnabled = 1;
    cmpDome = new ccClump( (ccClumpChunk *)ccsc->GetChunk( "CMP_ex31exp1" ) );
    ccVu0ClearVector( scale );
    transparency = 1.0f;
    ccVu0ZeroVector( offset );
    offset[3] = 1.0f;
    gp = new ccParticleGenerator( &BurstSmokeGenerator[0], &BurstSmokeForceField[0], 0, 0, 0 );
    sceVu0CopyVector( gp->pos, pos );
    sceVu0CopyVector( gp->offset, offset );
    startParticleGenerator( gp );
    gp2 = new ccParticleGenerator( &BurstSmokeGenerator[0], &BurstSmokeForceField[0], 0, 0, 0 );
    sceVu0CopyVector( offset, pos );
    offset[2] += 50.0f;
    sceVu0CopyVector( gp2->pos, offset );
    startParticleGenerator( gp2 );
    ccEnemyEffDust( pos, 10, 5.0f );
}

/*
================
ccBossEffExplode::~ccBossEffExplode
================
*/
ccBossEffExplode::~ccBossEffExplode()
{
    delete anm;
    delete cmpDome;
}

/*
================
ccBossEffExplode::Draw
================
*/
#ifdef NON_MATCHING // 004640e0 Draw__16ccBossEffExplodeFv
void ccBossEffExplode::Draw()
{
    float dirc[4];
    float s[4];
    int aws;

    aws = anm->AnimateForward();
    s[0] = s[1] = s[2] = 5.0f;
    s[3] = 1.0f;
    scale[0] += 1.5f;
    scale[1] += 1.5f;
    scale[2] += 1.5f;
    transparency -= 0.05f;
    if ( transparency < 0.0f )
    {
        transparency = 0.0f;
    }
    cmpDome->SetMatrix_PosRotZYXScale( pos, dirc, scale );
    cmpDome->SetTransparency( transparency );
    cmpDome->Draw();
    sceVu0CopyVector( dirc, plw.pw->dirc );
    anm->SetMatrix_PosRotZYXScale( pos, dirc, s );
    anm->Draw();
    if ( aws && transparency == 0.0f )
    {
        m_bEnabled = 0;
    }
}
#endif

/*
================
ccBossEffBlazeMissile::~ccBossEffBlazeMissile
================
*/
ccBossEffBlazeMissile::~ccBossEffBlazeMissile()
{
    if ( EffCmp )
    {
        delete EffCmp;
    }
    if ( EffEobj )
    {
        delete EffEobj;
    }
    if ( EffAnm )
    {
        delete EffAnm;
    }
}

/*
================
ccBossEffBlazeMissile::ccBossEffBlazeMissile
================
*/
ccBossEffBlazeMissile::ccBossEffBlazeMissile( float (*vec)[4], int ModelFlg, int (*func)(float *, int), ccBossCam *Cam )
{
    char *CMPSTR = 0; // the debug info records it; nothing reads it

    t = 0.0f;
    EnyFlg = 0;
    Enyint = 0;
    NO = ModelFlg;
    m_cbFunc = func;
    EffEobj = 0;
    EffAnm = 0;
    EffCmp = 0;
    Transparency = 1.0f;
    ccVu0ClearVector( Scale );
    ccVu0ClearVector( Rot );
    Rot[0] = PI / 2.0f;
    sceVu0CopyVector( Vec1, vec[0] );
    sceVu0CopyVector( Vec2, vec[1] );
    sceVu0CopyVector( Vec3, vec[2] );
    sceVu0CopyVector( Vec4, vec[3] );
    bossCam = Cam;
    Effccsc = ccStream::GetCCSAdrs( "particle" );
    EffAnm = new ccAnm;
    EffAnm->SetAnm( Effccsc, "ANM_x300", 0 );
    m_bEnabled = 1;
    sceVu0CopyVector( Pos, Vec1 );
    Pgp = new ccParticleGenerator( &MissileSmokeGenerator[3], &MissileSmokeForceField[2], 0, 0, 0 );
    Pgp->SyncPos( Pos );
    Pgp->SyncRot( Rot );
    if ( Pgp )
    {
        Pgp->distSW = 0;
    }
    Pgp2 = new ccParticleGenerator( &MissileSmokeGenerator[4], &MissileSmokeForceField[3], 0, 0, 0 );
    Pgp2->SyncPos( Pos );
    Pgp2->SyncRot( Rot );
    if ( Pgp2 )
    {
        Pgp2->distSW = 0;
    }
    startParticleGenerator( Pgp );
    startParticleGenerator( Pgp2 );
    ccVu0ClearVector( QuakeVector );
    QuakeVector[0] = 10.0f;
    QuakeVector[1] = 10.0f;
    QuakeVector[2] = 10.0f;
}

/*
================
ccBossEffBlazeMissile::Draw
================
*/
void ccBossEffBlazeMissile::Draw()
{
    float PosP[4];
    float TPosP[4];
    float tempRot[4];
    float Tscale[4];
    float Spoint;
    float Tpoint;
    int anmFlg;
    int no;
    ccParticleGenerator *gp;
    ccParticleGenerator *gp2;
    ccParticleGenerator *gp3;
    ccParticleGenerator *gp4;
    ccParticleGenerator *gp5;

    Spoint = 0.8f;
    Tpoint = 0.013f;
    ccVu0ClearVector( PosP );
    ccVu0ClearVector( TPosP );
    ccVu0ClearVector( tempRot );
    ccVu0ClearVector( Tscale );
    Tscale[0] = 3.0f;
    Tscale[1] = 3.0f;
    Tscale[2] = 3.0f;
    if ( 0.0f == t )
    {
        ccSeOn3DNote( 0x39, Pos, 0x3c );
    }
    if ( !EnyFlg )
    {
        Spline();
        ccTransPosW2P( PosP, Pos );
        ccTransPosW2P( TPosP, Vec4 );
        Rot[0] = ccGetDirc( PosP, TPosP );
        EffAnm->Animate();
        ccAnmSetTp( EffAnm, 0.5f );
        EffAnm->SetMatrix_PosRotXYZScale( Pos, Rot, Tscale );
        EffAnm->Draw();
    }
    else
    {
        Scale[0] += Spoint;
        Scale[1] += Spoint;
        Scale[2] += Spoint;
        for ( no = 0; no < 3; no++ )
        {
            if ( Scale[no] > 100.0f )
            {
                Scale[no] = 100.0f;
            }
        }
        Transparency -= Tpoint;
        Tscale[2] = 4.0f;
        Tscale[1] = 4.0f;
        Tscale[0] = 4.0f;
        if ( NO == 1 )
        {
            anmFlg = EffAnm->AnimateForward();
            EffAnm->SetMatrix_PosRotXYZScale( Pos, tempRot, Tscale );
            EffAnm->Draw();
            if ( anmFlg )
            {
                ccAnmSetAnm( EffAnm, Effccsc, "ANM_x305", EffAnm->anmChunk->frameMax );
            }
        }
    }
    if ( t > 0.984 && !EnyFlg )
    {
        Pgp->ParticleKill();
        Pgp2->ParticleKill();
        ccVu0ClearVector( Rot );
        EnyFlg = 1;
        if ( NO == 1 )
        {
            sceVu0CopyVector( offset, Pos );
            gp = new ccParticleGenerator( &BurstSmokeGenerator[2], &BurstSmokeForceField[10], 0, 0, 0 );
            sceVu0CopyVector( gp->pos, offset );
            if ( gp )
            {
                gp->distSW = 0;
            }
            startParticleGenerator( gp );
            gp2 = new ccParticleGenerator( &BurstSmokeGenerator[2], &BurstSmokeForceField[2], 0, 0, 0 );
            if ( gp2 )
            {
                gp2->distSW = 0;
            }
            offset[2] += 70.0f;
            sceVu0CopyVector( gp2->pos, offset );
            startParticleGenerator( gp2 );
            gp3 = new ccParticleGenerator( &BurstSmokeGenerator[3], &BurstSmokeForceField[16], &BurstSmokeForceField[2], 0, 0 );
            if ( gp3 )
            {
                gp3->distSW = 0;
            }
            sceVu0CopyVector( gp3->pos, offset );
            startParticleGenerator( gp3 );
            gp4 = new ccParticleGenerator( &BurstSmokeGenerator[4], &BurstSmokeForceField[3], &BurstSmokeForceField[2], 0, 0 );
            offset[2] = 0.0f;
            sceVu0CopyVector( gp4->pos, offset );
            if ( gp4 )
            {
                gp4->distSW = 0;
            }
            startParticleGenerator( gp4 );
            gp5 = new ccParticleGenerator( &BurstSmokeGenerator[7], &BurstSmokeForceField[6], &BurstSmokeForceField[7], &BurstSmokeForceField[8], 0 );
            offset[2] += 90.0f;
            sceVu0CopyVector( gp5->pos, offset );
            if ( gp5 )
            {
                gp5->distSW = 0;
            }
            startParticleGenerator( gp5 );
            ccEnemyEffDust( Pos, 10, 5.0f );
            ccSeOn3DNote( 0x23, Pos, 0x3c );
            EffAnm->SetAnm( Effccsc, "ANM_x305", 0 );
        }
    }
    if ( EnyFlg )
    {
        Enyint++;
        if ( bossCam )
        {
            bossCam->QuakeCam( QuakeVector );
        }
    }
    if ( Enyint > 20 )
    {
        if ( m_cbFunc )
        {
            if ( m_cbFunc( Pos, 7 ) )
            {
                m_bEnabled = 0;
            }
        }
        else
        {
            m_bEnabled = 0;
        }
    }
    t += Tpoint;
}

/*
================
ccBossEffBlazeMissile::Spline
================
*/
void ccBossEffBlazeMissile::Spline()
{
    float T;
    float b1;
    float b2;
    float b3;
    float b4;

    T = 1.0f - t;
    b1 = T * T * T;
    b2 = t * ( 3.0f * T * T );
    b3 = t * ( 3.0f * T * t );
    b4 = t * t * t;
    Pos[0] = Vec1[0] * b1 + Vec2[0] * b2 + Vec3[0] * b3 + Vec4[0] * b4;
    Pos[1] = Vec1[1] * b1 + Vec2[1] * b2 + Vec3[1] * b3 + Vec4[1] * b4;
    Pos[2] = Vec1[2] * b1 + Vec2[2] * b2 + Vec3[2] * b3 + Vec4[2] * b4;
    Pos[3] = 1.0f;
}

/*
================
ccBossEffMeteoriteMissile::~ccBossEffMeteoriteMissile
================
*/
ccBossEffMeteoriteMissile::~ccBossEffMeteoriteMissile()
{
    if ( EffCmp )
    {
        delete EffCmp;
    }
    if ( EffEobj )
    {
        delete EffEobj;
    }
    if ( EffAnm )
    {
        delete[] EffAnm;
    }
    delete[] End;
    delete[] Start;
    delete[] Pos2;
    delete[] Pos3;
    delete[] t;
    delete[] Time;
    delete[] NowPos;
    delete[] EnyFlg;
    delete[] Enyint;
}

/*
================
ccBossEffMeteoriteMissile::ccBossEffMeteoriteMissile
================
*/
ccBossEffMeteoriteMissile::ccBossEffMeteoriteMissile( float (*POS)[4], float range, int IN, int OUT, int (*func)(float *), ccBossCam *Cam )
{
    char *CMPSTR = 0; // the debug info records it; nothing reads it
    int no;
    float mat[4][4];
    float rndRange;
    float Xrot;

    t = 0;
    EnyFlg = 0;
    Enyint = 0;
    bossCam = Cam;
    m_cbFunc = func;
    EffEobj = 0;
    EffAnm = 0;
    EffCmp = 0;
    Transparency = 1.0f;
    ccVu0ClearVector( Scale );
    ccVu0ClearVector( Rot );
    sceVu0CopyVector( Pos, POS[0] );
    INnum = IN;
    OUTnum = OUT;
    End = new float[INnum][4];
    rndRange = 0.5f;
    for ( no = 0; no < INnum; no++ )
    {
        sceVu0UnitMatrix( mat );
        ccVu0ClearVector( End[no] );
        sceVu0RotMatrixZ( mat, mat, ccRandF( 3.14f ) );
        End[no][1] = range * ( 1.0f - rndRange ) + ccRandF( range * rndRange );
        End[no][1] = fabs( End[no][1] );
        sceVu0ApplyMatrix( End[no], mat, End[no] );
    }
    Start = new float[INnum][4];
    Pos2 = new float[INnum][4];
    Pos3 = new float[INnum][4];
    Xrot = PI * -0.8125f;
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixX( mat, mat, Xrot );
    for ( no = 0; no < INnum; no++ )
    {
        ccVu0ClearVector( Start[no] );
        ccVu0ClearVector( Pos2[no] );
        ccVu0ClearVector( Pos3[no] );
        Start[no][1] = -500.0f;
        Pos2[no][1] = -500.0f;
        Pos3[no][1] = -500.0f;
        sceVu0ApplyMatrix( Start[no], mat, Start[no] );
        sceVu0ApplyMatrix( Pos2[no], mat, Pos2[no] );
        sceVu0ApplyMatrix( Pos3[no], mat, Pos3[no] );
        sceVu0AddVector( Pos3[no], End[no], Pos3[no] );
        sceVu0AddVector( Pos2[no], Pos3[no], Pos2[no] );
        sceVu0AddVector( Pos2[no], Pos3[no], Pos2[no] );
        sceVu0AddVector( Start[no], Pos2[no], Start[no] );
    }
    t = new float[INnum];
    Time = new float[INnum];
    for ( no = 0; no < INnum; no++ )
    {
        t[no] = ccRandF( 0.03f );
        t[no] = 0.03f + fabs( t[no] );
        Time[no] = 0.0f;
    }
    Effccsc = ccStream::GetCCSAdrs( "particle" );
    EffAnm = new ccAnm[INnum];
    for ( no = 0; no < INnum; no++ )
    {
        EffAnm[no].SetAnm( Effccsc, "ANM_x300", 0 );
    }
    m_bEnabled = 1;
    QuakeVector[0] = 30.0f;
    QuakeVector[1] = 40.0f;
    QuakeVector[2] = 50.0f;
    NowPos = new float[INnum][4];
    for ( no = 0; no < INnum; no++ )
    {
        Pgptemp[no] = 0;
        Pgptemp2[no] = 0;
        Pgptemp3[no] = 0;
    }
    for ( no = 0; no < INnum; no++ )
    {
        Pgptemp2[no] = new ccParticleGenerator( &MissileSmokeGenerator[6], &MissileSmokeForceField[5], 0, 0, 0 );
        Pgptemp2[no]->SyncPos( NowPos[no] );
        if ( Pgptemp2[no] )
        {
            Pgptemp2[no]->distSW = 0;
        }
        startParticleGenerator( Pgptemp2[no] );
        Pgptemp[no] = new ccParticleGenerator( &MissileSmokeGenerator[7], &MissileSmokeForceField[6], 0, 0, 0 );
        Pgptemp[no]->SyncPos( NowPos[no] );
        if ( Pgptemp[no] )
        {
            Pgptemp[no]->distSW = 0;
        }
        startParticleGenerator( Pgptemp[no] );
    }
    EnyFlg = new unsigned char[INnum];
    Enyint = new int[INnum];
    for ( no = 0; no < INnum; no++ )
    {
        EnyFlg[no] = 0;
        Enyint[no] = 0;
    }
}

/*
================
ccBossEffMeteoriteMissile::Draw
================
*/
void ccBossEffMeteoriteMissile::Draw()
{
    float PosP[4];
    float TPosP[4];
    float tempRot[4];
    float Tscale[4];
    int no;
    float Spoint = 0.0f; // the debug info records it; nothing reads it
    float Tpoint = 0.0f; // the debug info records it; nothing reads it
    ccParticleGenerator *gp;
    ccParticleGenerator *killgp = 0; // the debug info records these three; nothing reads them
    ccParticleGenerator *killgp2 = 0;
    ccParticleGenerator *killgp3 = 0;
    float rot[4];
    int v;
    float dmy[4];

    ccVu0ClearVector( PosP );
    ccVu0ClearVector( TPosP );
    ccVu0ClearVector( tempRot );
    ccVu0ClearVector( Tscale );
    Tscale[0] = 3.0f;
    Tscale[1] = 3.0f;
    Tscale[2] = 3.0f;
    for ( no = 0; no < INnum; no++ )
    {
        if ( !EnyFlg[no] )
        {
            Spline( NowPos[no], Start[no], Pos2[no], Pos3[no], End[no], Time[no] );
            sceVu0AddVector( NowPos[no], Pos, NowPos[no] );
            ccAnmSetTp( &EffAnm[no], 0.5f );
            EffAnm[no].SetMatrix_PosRotXYZScale( NowPos[no], tempRot, Tscale );
            EffAnm[no].Draw();
        }
        if ( Time[no] > 0.984 && !EnyFlg[no] )
        {
            ccVu0ClearVector( rot );
            cameraGetRot( rot, 2 );
            v = 75;
            Pgptemp[no]->ParticleDelete();
            Pgptemp2[no]->ParticleDelete();
            EnyFlg[no] = 1;
            ccSeOn3DNote( 0x23, Pos, 0x3c );
            if ( no == 0 )
            {
                gp = new ccParticleGenerator( &BurstSmokeGenerator[8], &BurstSmokeForceField[11], &BurstSmokeForceField[12], &BurstSmokeForceField[13], 0 );
                sceVu0CopyVector( gp->pos, Pos );
                if ( gp )
                {
                    gp->distSW = 0;
                }
                startParticleGenerator( gp );
                gp = new ccParticleGenerator( &BurstSmokeGenerator[9], &BurstSmokeForceField[11], &BurstSmokeForceField[12], &BurstSmokeForceField[14], 0 );
                sceVu0CopyVector( gp->pos, Pos );
                if ( gp )
                {
                    gp->distSW = 0;
                }
                startParticleGenerator( gp );
                ccVu0ClearVector( dmy );
                dmy[2] = 120.0f;
                gp = new ccParticleGenerator( &BurstSmokeGenerator[11], &BurstSmokeForceField[17], &BurstSmokeForceField[12], &BurstSmokeForceField[16], 0 );
                sceVu0AddVector( dmy, dmy, Pos );
                sceVu0CopyVector( gp->pos, dmy );
                if ( gp )
                {
                    gp->distSW = 0;
                }
                startParticleGenerator( gp );
                rot[2] -= PI;
                rot[0] = 0.0f;
                rot[1] = 0.0f;
                if ( rot[2] > PI )
                {
                    rot[2] -= PI * 2.0f;
                }
                if ( rot[2] < -PI )
                {
                    rot[2] += PI * 2.0f;
                }
                effSmokeRock( NowPos[no], rot, v, 0, 20, -1 );
            }
        }
        if ( EnyFlg[no] )
        {
            Enyint[no]++;
            if ( bossCam && Enyint[no] < 60 )
            {
                bossCam->QuakeCam( QuakeVector );
            }
        }
        if ( no == 0 && ( Enyint[no] == 20 || Enyint[no] == 60 ) && m_cbFunc )
        {
            m_cbFunc( Pos );
        }
        Time[no] += t[no];
    }
    for ( no = 0; no < INnum; no++ )
    {
        if ( EnyFlg[no] == 1 )
        {
            if ( Enyint[no] < 90 )
            {
                return;
            }
        }
        else
        {
            return;
        }
    }
    m_bEnabled = 0;
}

/*
================
ccBossEffMeteoriteMissile::Spline
================
*/
void ccBossEffMeteoriteMissile::Spline( float *Pos, float *Vec1, float *Vec2, float *Vec3, float *Vec4, float t )
{
    float T;
    float b1;
    float b2;
    float b3;
    float b4;

    T = 1.0f - t;
    b1 = T * T * T;
    b2 = t * ( 3.0f * T * T );
    b3 = t * ( 3.0f * T * t );
    b4 = t * t * t;
    Pos[0] = Vec1[0] * b1 + Vec2[0] * b2 + Vec3[0] * b3 + Vec4[0] * b4;
    Pos[1] = Vec1[1] * b1 + Vec2[1] * b2 + Vec3[1] * b3 + Vec4[1] * b4;
    Pos[2] = Vec1[2] * b1 + Vec2[2] * b2 + Vec3[2] * b3 + Vec4[2] * b4;
    Pos[3] = 1.0f;
}

/*
================
ccBossEffThunderbolt::~ccBossEffThunderbolt
================
*/
ccBossEffThunderbolt::~ccBossEffThunderbolt()
{
    delete EffCmp;
    delete[] BreakPoint;
    delete[] Spot;
}

/*
================
ccBossEffThunderbolt::ccBossEffThunderbolt
================
*/
ccBossEffThunderbolt::ccBossEffThunderbolt( float *vec, int SetTime, int Ran, short num, ThunderData *dat )
{
    ccClutChunk *old;
    ccClutChunk *tempChunk;
    char *PlaStr = 0; // the debug info records it; nothing reads it
    char *CmpStr;
    char *CLUT;
    char *CLUTSTR;

    Num = num;
    Time = SetTime;
    BottomRange = Ran;
    EndFlg = 0;
    if ( dat )
    {
        DefaultScale = dat->DefaultScale;
        RandScale = dat->RandScale;
        DefaultAngle = dat->DefaultAngle;
        RandAngle = dat->RandAngle;
        Thunder_Mode = dat->Mode;
        flg = dat->EFF_SW;
        flg2 = dat->EFF_SW;
        sceVu0CopyVector( RndPoint, dat->RndPoint );
    }
    else
    {
        flg = 1;
        flg2 = 1;
        DefaultScale = 1;
        RandScale = 10;
        DefaultAngle = 0.0f;
        RandAngle = PI;
        Thunder_Mode = 1;
        RndPoint[0] = 100.0f;
        RndPoint[1] = 100.0f;
        RndPoint[2] = 100.0f;
        RndPoint[3] = 1.0f;
        DefaultData.DefaultScale = DefaultScale;
        DefaultData.RandScale = RandScale;
        DefaultData.DefaultAngle = DefaultAngle;
        DefaultData.RandAngle = RandAngle;
        DefaultData.Mode = Thunder_Mode;
        DefaultData.EFF_SW = flg;
        ccVu0ClearVector( DefaultData.OffSet );
        sceVu0CopyVector( DefaultData.RndPoint, RndPoint );
    }
    sceVu0CopyVector( CenterPos, vec );
    CLUT = "CLT_x012";
    switch ( Thunder_Mode )
    {
    case 0:
        CLUTSTR = CLUT;
        break;
    case 1:
        CLUTSTR = "CLT_x012c1";
        break;
    default:
        CLUTSTR = CLUT;
        break;
    }
    CmpStr = "CMP_x012";
    Effccsc = ccStream::GetCCSAdrs( "particle" );
    EffCmp = new ccClump( (ccClumpChunk *)Effccsc->GetChunk( CmpStr ) );
    EffCmp->Duplicate( 0x2000 );
    tempChunk = (ccClutChunk *)Effccsc->GetChunk( CLUTSTR );
    old = (ccClutChunk *)Effccsc->GetChunk( CLUT );
    EffCmp->ChangeClut( tempChunk, old );
    BreakPoint = new short[Num];
    SetBreakPoint();
    UnitPoint();
    m_bEnabled = 1;
    hoge = 0;
}

/*
================
ccBossEffThunderbolt::UnitPoint
================
*/
#ifdef NON_MATCHING // 00466240 UnitPoint__20ccBossEffThunderboltFv
void ccBossEffThunderbolt::UnitPoint()
{
    float mat[4][4];
    float B;
    int i;

    B = BottomRange / 10;
    Spot = (float ( * )[4])new float[Num * 4];
    for ( i = 0; i < Num; i++ )
    {
        sceVu0UnitMatrix( mat );
        ccVu0ClearVector( Spot[i] );
        sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
        Spot[i][1] = BottomRange - ccRandF( B );
        sceVu0ApplyMatrix( Spot[i], mat, Spot[i] );
        sceVu0AddVector( Spot[i], CenterPos, Spot[i] );
    }
}
#endif

/*
================
ccBossEffThunderbolt::SetBreakPoint
================
*/
void ccBossEffThunderbolt::SetBreakPoint()
{
    int i;

    for ( i = 0; i < Num; i++ )
    {
        BreakPoint[i] = abs( ccRand() % 8 ) + 10;
    }
}

/*
================
ccBossEffThunderbolt::Draw
================
*/
void ccBossEffThunderbolt::Draw()
{
    int tempBre;
    int i;
    float temp[4];
    float tempSpot[4];
    float tempSpotNew[4];
    float NewPos[4];
    float VecScale[4];
    float VecRot[4];
    float ModelRange;
    float range;
    float XRot;
    float YRot;
    float ZRot;
    float Rot;
    float NextMat[4][4];
    float Mat[4][4];
    float ModelMat[4][4];
    float TestMat[4][4];
    int scale;
    ccParticleGenerator *gp;
    ccParticleGenerator *gp2;

    if ( flg )
    {
        MissileSmokeGenerator[8].gLife = Time;
        if ( BottomRange + 100 < 350 )
        {
            MissileSmokeGenerator[8].gRadius = 350.0f;
        }
        else
        {
            MissileSmokeGenerator[8].gRadius = BottomRange + 100;
        }
        gp = new ccParticleGenerator( &MissileSmokeGenerator[8], &MissileSmokeForceField[9], 0, 0, 0 );
        sceVu0AddVector( CenterPos, CenterPos, DefaultData.OffSet );
        sceVu0CopyVector( gp->pos, CenterPos );
        if ( gp )
        {
            gp->SetDistSW( 0 );
        }
        startParticleGenerator( gp );
        flg = 0;
    }
    i = 0;
    while ( i < Num )
    {
        ccVu0ClearVector( tempSpotNew );
        ccVu0ClearVector( temp );
        ccVu0ClearVector( NewPos );
        ccVu0ClearVector( VecScale );
        ccVu0ClearVector( VecRot );
        sceVu0UnitMatrix( Mat );
        sceVu0UnitMatrix( NextMat );
        sceVu0UnitMatrix( TestMat );
        ModelRange = 200.0f;
        range = ModelRange * 0.0011111111f;
        scale = DefaultScale + abs( ccRand() % RandScale );
        YRot = ccRandF( PI );
        ZRot = ccRandF( PI );
        Mat[0][0] = (float)scale;
        Mat[1][1] = range;
        Mat[2][2] = (float)scale;
        NewPos[1] = ModelRange;
        Rot = ccRandF( PI );
        XRot = DefaultAngle + fabs( ccRandF( RandAngle ) );
        sceVu0RotMatrixX( Mat, Mat, XRot );
        sceVu0RotMatrixZ( Mat, Mat, Rot );
        sceVu0RotMatrixX( TestMat, TestMat, XRot );
        sceVu0RotMatrixZ( TestMat, TestMat, Rot );
        sceVu0CopyVector( tempSpot, Spot[i] );
        tempSpot[0] += ccRandF( RndPoint[0] );
        tempSpot[1] += ccRandF( RndPoint[1] );
        tempSpot[2] += ccRandF( RndPoint[2] );
        sceVu0TransMatrix( ModelMat, Mat, tempSpot );
        sceVu0ApplyMatrix( tempSpotNew, TestMat, NewPos );
        sceVu0AddVector( tempSpotNew, tempSpotNew, tempSpot );
        ccSetCoordMatrix( EffCmp, ModelMat );
        EffCmp->Draw();
        for ( tempBre = 0; tempBre < BreakPoint[i]; tempBre++ )
        {
            sceVu0UnitMatrix( Mat );
            sceVu0UnitMatrix( NextMat );
            sceVu0UnitMatrix( TestMat );
            ccVu0ClearVector( NewPos );
            Mat[0][0] = (float)scale;
            Mat[1][1] = range;
            Mat[2][2] = (float)scale;
            NewPos[1] = ModelRange;
            Rot = ccRandF( PI );
            XRot = DefaultAngle + fabs( ccRandF( RandAngle ) );
            sceVu0RotMatrixX( Mat, Mat, XRot );
            sceVu0RotMatrixZ( Mat, Mat, Rot );
            sceVu0RotMatrixX( TestMat, TestMat, XRot );
            sceVu0RotMatrixZ( TestMat, TestMat, Rot );
            sceVu0CopyVector( tempSpot, tempSpotNew );
            sceVu0TransMatrix( ModelMat, Mat, tempSpot );
            sceVu0ApplyMatrix( tempSpotNew, TestMat, NewPos );
            sceVu0AddVector( tempSpotNew, tempSpotNew, tempSpot );
            ccSetCoordMatrix( EffCmp, ModelMat );
            EffCmp->Draw();
        }
        i++;
    }
    if ( hoge++ == Time )
    {
        m_bEnabled = 0;
        EndFlg = 1;
        if ( flg2 )
        {
            gp2 = new ccParticleGenerator( &BurstSmokeGenerator[10], &BurstSmokeForceField[15], 0, 0, 0 );
            if ( gp2 )
            {
                gp2->SetDistSW( 0 );
            }
            sceVu0CopyVector( gp2->pos, CenterPos );
            startParticleGenerator( gp2 );
        }
    }
}

/*
================
ccBossEffLight::ccBossEffLight
================
*/
#ifdef NON_MATCHING // 00466a30 __ct__14ccBossEffLightFPfiii
ccBossEffLight::ccBossEffLight( float *vec, int setmode, int settime, int setdelay )
{
    float amb[4] = { 0.4f, 0.4f, 0.4f, 2.0f };
    float Matrix[4][4];
    float tempMatrix[4][4];

    sceVu0CopyVector( Vec, vec );
    Time = settime;
    Delay = setdelay;
    Mode = setmode;
    count = 0;
    count2 = 0;
    EnyFlg = 0;
    Enyint = 0;
    Enyfloat = 0.0f;
    light = 0;
    light2 = 0;
    light3 = 0;
    light = new ccOmniLight;
    ccVu0ClearVector( Lpos );
    ccVu0ClearVector( Lrot );
    Lpos[0] = 0.0f;
    Lpos[1] = 200.0f;
    Lpos[2] = 200.0f;
    switch ( Mode )
    {
    case 0:
        Lpos[2] += 100.0f;
        break;
    case 1:
        break;
    case 2:
        break;
    }
    sceVu0UnitMatrix( tempMatrix );
    sceVu0UnitMatrix( Matrix );
    sceVu0ApplyMatrix( Pos, Matrix, Lpos );
    sceVu0AddVector( Pos, Pos, Vec );
    Lrot[0] = PI;
    light->SetTransMatrix( Pos );
    ccSetColor( light->color, 1, 1.0f );
    m_bEnabled = 1;
}
#endif

/*
================
ccBossEffLight::~ccBossEffLight
================
*/
ccBossEffLight::~ccBossEffLight()
{
    ccDelLight( light );
    delete light;
    if ( light2 )
    {
        ccDelLight( light2 );
        delete light2;
    }
    if ( light3 )
    {
        ccDelLight( light3 );
        delete light3;
    }
}

/*
================
ccBossEffLight::Draw
================
*/
void ccBossEffLight::Draw()
{
    float color;
    float Matrix[4][4];
    float tempMatrix[4][4];
    float tempVec[4];

    if ( Delay > 0 )
    {
        Delay--;
    }
    else
    {
        if ( Delay == 0 )
        {
            Delay = -1;
            ccAddLight( light );
            if ( light2 )
            {
                ccAddLight( light2 );
            }
            if ( light3 )
            {
                ccAddLight( light3 );
            }
        }
        Time--;
        sceVu0UnitMatrix( tempMatrix );
        sceVu0UnitMatrix( Matrix );
        ccVu0ClearVector( CamRot );
        ccVu0ClearVector( tempVec );
        switch ( Mode )
        {
        case 0:
            cameraGetRot( CamRot, camID );
            Enyfloat = CamRot[2];
            count2++;
            if ( CamRot[2] > PI )
            {
                CamRot[2] -= PI * 2.0f;
            }
            if ( CamRot[2] < -PI )
            {
                CamRot[2] += PI * 2.0f;
            }
            if ( Enyfloat > PI )
            {
                Enyfloat -= PI * 2.0f;
            }
            if ( Enyfloat < -PI )
            {
                Enyfloat += PI * 2.0f;
            }
            sceVu0RotMatrixX( Matrix, Matrix, -PI / 2.0f );
            sceVu0RotMatrixZ( Matrix, Matrix, Enyfloat );
            sceVu0ApplyMatrix( Pos, Matrix, Lpos );
            sceVu0AddVector( Pos, Pos, Vec );
            if ( count >= 250 )
            {
                EnyFlg = 1;
            }
            if ( !EnyFlg )
            {
                count += 10;
            }
            else
            {
                count -= 10;
            }
            if ( EnyFlg == 1 && Enyint < 15 )
            {
                Enyint++;
                count = 255;
            }
            color = ( count << 16 ) | ( ( count >= 2 ) << 8 ) | ( count >= 2 );
            light->SetColor( (unsigned int)color, 1.0f );
            light->SetTransMatrix( Pos );
            break;
        case 1:
            cameraGetRot( CamRot, camID );
            CamRot[2] = CamRot[2];
            if ( CamRot[2] > PI )
            {
                CamRot[2] -= PI * 2.0f;
            }
            if ( CamRot[2] < -PI )
            {
                CamRot[2] += PI * 2.0f;
            }
            sceVu0RotMatrixX( Matrix, tempMatrix, ccRandF( 0.5f ) );
            sceVu0RotMatrixZ( Matrix, tempMatrix, CamRot[2] );
            count++;
            sceVu0ApplyMatrix( Pos, Matrix, Lpos );
            sceVu0AddVector( Pos, Pos, Vec );
            if ( count % 3 == 0 )
            {
                ccSetColor( light->color, 0x555555, 1.0f );
                light->SetTransMatrix( Pos );
            }
            else
            {
                ccSetColor( light->color, 0xffab44, 1.0f );
            }
            break;
        case 2:
            cameraGetRot( CamRot, camID );
            CamRot[2] = CamRot[2];
            count2++;
            if ( count2 >= 15 )
            {
                Enyfloat -= 0.6f;
                count2 = 15;
            }
            else
            {
                Enyfloat = CamRot[2];
            }
            if ( CamRot[2] > PI )
            {
                CamRot[2] -= PI * 2.0f;
            }
            if ( CamRot[2] < -PI )
            {
                CamRot[2] += PI * 2.0f;
            }
            if ( Enyfloat > PI )
            {
                Enyfloat -= PI * 2.0f;
            }
            if ( Enyfloat < -PI )
            {
                Enyfloat += PI * 2.0f;
            }
            sceVu0RotMatrixX( Matrix, Matrix, -PI * 0.49f );
            sceVu0RotMatrixZ( Matrix, Matrix, Enyfloat );
            sceVu0ApplyMatrix( Pos, Matrix, Lpos );
            sceVu0ApplyMatrix( tempVec, tempMatrix, Lpos );
            sceVu0AddVector( Pos, Pos, Vec );
            sceVu0AddVector( tempVec, tempVec, Vec );
            if ( count >= 250 )
            {
                EnyFlg = 1;
            }
            if ( !EnyFlg )
            {
                count += 10;
            }
            else
            {
                count -= 10;
            }
            if ( EnyFlg == 1 && Enyint < 15 )
            {
                Enyint++;
                count = 255;
            }
            color = count;
            light->SetColor( (unsigned int)color, 1.0f );
            light->SetTransMatrix( Pos );
            break;
        }
    }
    if ( Time < 0 )
    {
        m_bEnabled = 0;
    }
}

/*
================
ccBossEffMagicalBall::~ccBossEffMagicalBall
================
*/
ccBossEffMagicalBall::~ccBossEffMagicalBall()
{
    if ( EffAnm )
    {
        delete EffAnm;
    }
    if ( PlaEff )
    {
        delete PlaEff;
    }
    if ( EffCmp )
    {
        delete EffCmp;
    }
    delete[] SBpoint1;
    delete[] SBpoint2;
    delete[] SBpoint3;
    delete[] SetT;
    delete[] TempT;
    delete[] RndSBpoint1;
    delete[] RndSBpoint2;
    delete[] RndSBpoint3;
    delete[] PlaPos;
    delete[] PlaPos2;
    delete[] Plasma_gp;
    delete[] Plasma_gp2;
    delete[] time;
    delete[] Mode;
}

/*
================
ccBossEffMagicalBall::InitData
================
*/
void ccBossEffMagicalBall::InitData( float ran, float *Setpos, ccBossBlur *pblur, int (*func)(float *, int) )
{
    int n;
    char *AnmStr;
    char *CmpStr = 0; // the debug info records it; nothing reads it
    char *PlaStr;
    char *ClutStr;

    AnmStr = "ANM_ex31exp3";
    PlaStr = "EFF_x007";
    ClutStr = "CLT_x007c1";
    EffCmp = 0;
    EffAnm = 0;
    PlaEff = 0;
    m_cbFunc = 0;
    blur = 0;
    if ( func )
    {
        m_cbFunc = func;
    }
    if ( pblur )
    {
        blur = pblur;
    }
    Effccsc = ccStream::GetCCSAdrs( "xeffect" );
    EffAnm = new ccAnm;
    EffAnm->SetAnm( Effccsc, AnmStr, 0 );
    EffAnm->Animate();
    Effccsc = ccStream::GetCCSAdrs( "particle" );
    PlaEff = new ccEff( (ccEffChunk *)Effccsc->GetChunk( PlaStr ), 1 );
    ccSetEffClut( PlaEff, Effccsc, ClutStr );
    PlaEff->scaleX = 1.5f;
    PlaEff->scaleY = 1.5f;
    EffMode = 1;
    NUM = 7;
    Count = 0;
    CFLG = 1;
    Transparency = 0.5f;
    ScalePoint = 0.0f;
    Delay = 0;
    MaxScale = ran;
    color = 0xf0f28;
    sceVu0CopyVector( Pos, Setpos );
    ccVu0ClearVector( Scale );
    ccVu0ClearVector( Rot );
    SBpoint1 = (float ( * )[4])new float[NUM * 4];
    SBpoint2 = (float ( * )[4])new float[NUM * 4];
    SBpoint3 = (float ( * )[4])new float[NUM * 4];
    RndSBpoint1 = (float ( * )[4])new float[NUM * 4];
    RndSBpoint2 = (float ( * )[4])new float[NUM * 4];
    RndSBpoint3 = (float ( * )[4])new float[NUM * 4];
    PlaPos = (float ( * )[4])new float[NUM * 4];
    PlaPos2 = (float ( * )[4])new float[NUM * 4];
    Plasma_gp = (ccParticleGenerator **)new float[NUM];
    Plasma_gp2 = (ccParticleGenerator **)new float[NUM];
    SetT = new float[NUM];
    TempT = new float[NUM];
    SetSpPoint();
    time = new float[NUM];
    Mode = (int *)new float[NUM];
    for ( n = 0; n < NUM; n++ )
    {
        time[n] = -fabs( ccRandF( 2.0f ) );
        Mode[n] = 0;
    }
}

/*
================
ccBossEffMagicalBall::Draw
================
*/
void ccBossEffMagicalBall::Draw()
{
    ccParticleGenerator *gp;
    float trans;
    int n;

    switch ( EffMode )
    {
    case 1:
            if ( EffCmp )
            {
                EffCmp->SetMatrix_PosRotXYZScale( Pos, Rot, Scale );
                EffCmp->SetTransparency( Transparency );
            }
            if ( EffAnm )
            {
                EffAnm->SetMatrix_PosRotXYZScale( Pos, Rot, Scale );
                EffAnm->localtp = Transparency;
            }
            if ( ScalePoint == 0.0f )
            {
                ccSeOnNote( 60, 32 );
                ccSeOnNote( 56, 60 );
            }
            ScalePoint += 1.5f;
        Scale[0] = ScalePoint;
            Scale[1] = ScalePoint;
            Scale[2] = ScalePoint;
            if ( ScalePoint > MaxScale )
            {
                EffMode++;
                Delay = 0;
                MissileSmokeGenerator[12].gLife = 150;
                MissileSmokeGenerator[10].gLife = 120;
                gp = new ccParticleGenerator( &MissileSmokeGenerator[12], &MissileSmokeForceField[13], &MissileSmokeForceField[22], 0, 0 );
                sceVu0CopyVector( gp->pos, Pos );
                gp->SetDistSW( 0 );
                startParticleGenerator( gp );
                gp = new ccParticleGenerator( &MissileSmokeGenerator[12], &MissileSmokeForceField[13], &MissileSmokeForceField[23], 0, 0 );
                sceVu0CopyVector( gp->pos, Pos );
                gp->SetDistSW( 0 );
                startParticleGenerator( gp );
                for ( n = 0; n < NUM; n++ )
                {
                    Plasma_gp[n] = new ccParticleGenerator( &MissileSmokeGenerator[10], &MissileSmokeForceField[11], 0, 0, 0 );
                    Plasma_gp[n]->SyncPos( PlaPos[n] );
                    Plasma_gp[n]->SetDistSW( 0 );
                    startParticleGenerator( Plasma_gp[n] );
                    Plasma_gp2[n] = new ccParticleGenerator( &MissileSmokeGenerator[10], &MissileSmokeForceField[11], 0, 0, 0 );
                    Plasma_gp2[n]->SyncPos( PlaPos2[n] );
                    Plasma_gp2[n]->SetDistSW( 0 );
                    startParticleGenerator( Plasma_gp2[n] );
                }
            }
    
        break;
    case 2:
            Delay++;
            if ( Delay < 120 )
            {
                if ( Delay % 6 == 0 )
                {
                    ccSeOnNote( 229, 60 );
                }
                DrawPlasma();
            }
            if ( Delay == 120 )
            {
                ccParticleGenerator *gp;
                gp = new ccParticleGenerator( &MissileSmokeGenerator[14], &MissileSmokeForceField[14], &MissileSmokeForceField[22], 0, 0 );
                sceVu0CopyVector( gp->pos, Pos );
                gp->SetDistSW( 0 );
                startParticleGenerator( gp );
            }
            if ( Delay == 150 )
            {
                EffMode++;
                Delay = 0;
                BlurDelay = 80;
            }
    
        break;
    case 3:
            if ( Delay++ == BlurDelay )
            {
                if ( blur )
                {
                    ccSetBossBlurColor( blur, 0x30808080 );
                    ccSetBossBlurScale( blur, 1.0f );
                }
                if ( m_cbFunc )
                {
                    m_cbFunc( Pos, 2 );
                }
                m_bEnabled = 0;
            }
            if ( Delay > 20 )
            {
                trans = EffAnm->localtp;
                trans -= 0.05f;
                if ( trans < 0.0f )
                {
                    trans = 0.0f;
                }
                EffAnm->localtp = trans;
                if ( blur )
                {
                    DePoint = BlurDelay - Delay;
                    if ( DePoint > 20 )
                    {
                        ccSetBossBlurScale( blur, (float)DePoint * 0.001f + 1.0f );
                    }
                    else
                    {
                        ABGR -= 0x2000000;
                        ccSetBossBlurColor( blur, ABGR );
                    }
                }
            }
            if ( Delay == 35 )
            {
                ccSeOnNote( 35, 60 );
            }
            if ( Delay == 30 )
            {
                if ( m_cbFunc )
                {
                    m_cbFunc( Pos, 1 );
                }
                ccSeOnNote( 40, 60 );
            }
            if ( Delay == 30 )
            {
                ccSeOnNote( 39, 60 );
            }
            if ( Delay == 20 )
            {
                ccParticleGenerator *gp;
                ccSeOn( 8 );
                ccSeOnNote( 39, 60 );
                if ( m_cbFunc )
                {
                    m_cbFunc( Pos, 3 );
                }
                if ( blur )
                {
                    ccSetBossBlurScale( blur, 1.06f );
                    ABGR = 0x60808080;
                    ccSetBossBlurColor( blur, ABGR );
                }
                scFadeDef->EntryFlash( 5, 0x50ffffff, 0.0f, 0.0f, 512.0f, 384.0f );
                gp = new ccParticleGenerator( &MissileSmokeGenerator[15], &MissileSmokeForceField[15], &MissileSmokeForceField[22], 0, 0 );
                sceVu0CopyVector( gp->pos, Pos );
                gp->SetDistSW( 0 );
                startParticleGenerator( gp );
                gp = new ccParticleGenerator( &MissileSmokeGenerator[15], &MissileSmokeForceField[15], &MissileSmokeForceField[23], 0, 0 );
                sceVu0CopyVector( gp->pos, Pos );
                gp->SetDistSW( 0 );
                startParticleGenerator( gp );
                gp = new ccParticleGenerator( &MissileSmokeGenerator[16], &MissileSmokeForceField[15], 0, 0, 0 );
                sceVu0CopyVector( gp->pos, Pos );
                gp->SetDistSW( 0 );
                startParticleGenerator( gp );
            }
    
        break;
    }
    if ( EffAnm )
    {
        EffAnm->Draw();
    }
}

/*
================
ccBossEffMagicalBall::DrawPlasma
================
*/
void ccBossEffMagicalBall::DrawPlasma()
{
    int n;
    int c;
    float PlPos[4];
    float SubScale[4];
    float Dammy[4];
    float PlPos2[4];
    float Mat[4][4];
    float Mat2[4][4];
    int nrot;

    SubScale[0] = 2.0f;
    SubScale[1] = 2.0f;
    SubScale[2] = 1.0f;
    ccVu0ClearVector( Dammy );
    sceVu0UnitMatrix( Mat );
    for ( n = 0; n < NUM; n++ )
    {
        if ( time[n] >= 0.0f )
        {
            if ( time[n] > 1.0f )
            {
                time[n] = 0.0f;
                Mode[n]++;
            }
            c = Mode[n];
            switch ( c )
            {
            case 1:
                Spline( PlPos, SBpoint3[n], SBpoint3[n], SBpoint2[n], SBpoint1[n], time[n] );
                break;
            case 2:
                Spline( PlPos, SBpoint3[n], SBpoint2[n], SBpoint1[n], Dammy, time[n] );
                break;
            case 3:
                Spline( PlPos, SBpoint2[n], SBpoint1[n], Dammy, Dammy, time[n] );
                break;
            case 4:
                if ( n != 0 && n % 3 == 0 && m_cbFunc )
                {
                    m_cbFunc( Pos, 0 );
                }
                Mode[n] = 0;
                SBpoint1[n][3] = 1.0f;
                SBpoint2[n][3] = 1.0f;
                SBpoint3[n][3] = 1.0f;
                SetT[n] -= TempT[n];
                break;
            }
            if ( SetT[n] < 0.0f )
            {
                SetT[n] = 1.0f;
            }
            sceVu0CopyVector( PlPos2, PlPos );
            sceVu0UnitMatrix( Mat );
            sceVu0RotMatrixX( Mat, Mat, Rot[0] );
            sceVu0RotMatrixY( Mat, Mat, Rot[1] );
            sceVu0RotMatrixZ( Mat, Mat, Rot[2] );
            sceVu0RotMatrixX( Mat2, Mat, -PI );
            sceVu0ApplyMatrix( PlPos, Mat, PlPos );
            sceVu0ApplyMatrix( PlPos2, Mat2, PlPos2 );
            sceVu0AddVector( PlaPos[n], Pos, PlPos );
            sceVu0AddVector( PlaPos2[n], Pos, PlPos2 );
        }
        time[n] += 0.2f;
    }
    Count++;
    if ( Count % 30 == 0 )
    {
        CFLG = -CFLG;
    }
    for ( nrot = 0; nrot < 3; nrot++ )
    {
        Rot[nrot] += 0.03f;
        if ( Rot[nrot] > PI )
        {
            Rot[nrot] -= PI * 2.0f;
        }
        if ( Rot[nrot] < -PI )
        {
            Rot[nrot] += PI * 2.0f;
        }
    }
}

/*
================
ccBossEffMagicalBall::SetSpPoint
================
*/
void ccBossEffMagicalBall::SetSpPoint()
{
    float Mat[4][4];
    int n;

    for ( n = 0; n < NUM; n++ )
    {
        ccVu0ClearVector( SBpoint1[n] );
        ccVu0ClearVector( SBpoint2[n] );
        ccVu0ClearVector( SBpoint3[n] );
        ccVu0ClearVector( RndSBpoint1[n] );
        ccVu0ClearVector( RndSBpoint2[n] );
        ccVu0ClearVector( RndSBpoint3[n] );
        sceVu0UnitMatrix( Mat );
        sceVu0RotMatrixX( Mat, Mat, ccRandF( PI ) );
        sceVu0RotMatrixY( Mat, Mat, ccRandF( PI ) );
        SBpoint1[n][0] = fabs( ccRandF( 100.0f ) ) + 150.0;
        SBpoint1[n][1] = -fabs( ccRandF( 100.0f ) ) - 350.0;
        SBpoint1[n][2] = fabs( ccRandF( 100.0f ) ) + 150.0;
        sceVu0ApplyMatrix( SBpoint1[n], Mat, SBpoint1[n] );
        SBpoint2[n][0] = fabs( ccRandF( 100.0f ) ) + 150.0;
        SBpoint2[n][1] = -fabs( ccRandF( 100.0f ) ) - 750.0;
        SBpoint2[n][2] = fabs( ccRandF( 100.0f ) ) + 150.0;
        sceVu0ApplyMatrix( SBpoint2[n], Mat, SBpoint2[n] );
        SBpoint3[n][0] = ccRandF( 100.0f );
        SBpoint3[n][1] = MaxScale * -17.5;
        SBpoint3[n][2] = ccRandF( 100.0f );
        sceVu0ApplyMatrix( SBpoint3[n], Mat, SBpoint3[n] );
        RndSBpoint1[n][0] = ccRandF( 10.0f );
        RndSBpoint1[n][1] = ccRandF( 10.0f );
        RndSBpoint1[n][2] = ccRandF( 15.0f );
        RndSBpoint2[n][0] = ccRandF( 10.0f );
        RndSBpoint2[n][1] = ccRandF( 5.0f );
        RndSBpoint2[n][2] = ccRandF( 5.0f );
        RndSBpoint3[n][0] = ccRandF( 5.0f );
        RndSBpoint3[n][1] = ccRandF( 10.0f );
        RndSBpoint3[n][2] = ccRandF( 8.0f );
        SetT[n] = 1.0f;
        TempT[n] = fabs( ccRandF( 0.1f ) );
    }
}

/*
================
ccBossEffMagicalBall::Spline
================
*/
void ccBossEffMagicalBall::Spline( float *pos, float *p1, float *p2, float *p3, float *p4, float time )
{
    float b1;
    float b2;
    float b3;
    float b4;
    float T3;
    float T2;

    T2 = time * time;
    T3 = time * T2;
    b1 = T3 * -0.5f + T2 - time * 0.5f;
    b2 = T3 * 1.5f + T2 * -2.5f + 1.0f;
    b3 = time * 0.5f + ( T3 * -1.5f + T2 * 2.0f );
    b4 = T3 * 0.5f - T2 * 0.5f;
    pos[0] = p1[0] * b1 + p2[0] * b2 + p3[0] * b3 + p4[0] * b4;
    pos[1] = p1[1] * b1 + p2[1] * b2 + p3[1] * b3 + p4[1] * b4;
    pos[2] = p1[2] * b1 + p2[2] * b2 + p3[2] * b3 + p4[2] * b4;
    pos[3] = 1.0f;
}

/*
================
HellSpecialExpress::Clear
================
*/
void HellSpecialExpress::Clear()
{
    int n;

    HellDataSet.blur = 0;
    HellDataSet.bossCam = 0;
    HellDataSet.cbFunc = 0;
    EndCount = 0;
    SoulNum = 0;
    ccsc = 0;
    BungAnm = 0;
    BungStartFlg = 0;
    target = 0;
    ccVu0ClearVector( Spoint1 );
    ccVu0ClearVector( Spoint2 );
    ccVu0ClearVector( Spoint3 );
    ccVu0ClearVector( Spoint4 );
    ccVu0ClearVector( BungPos );
    ccVu0ClearVector( BungRot );
    ccVu0ClearVector( BungScale );
    ccVu0ClearVector( targetCamPos );
    for ( n = 0; n < 5; n++ )
    {
        DCount[n] = 0;
        time[n] = 0.0f;
        ActProccess[n] = 0;
        Sgp[n] = 0;
        Kgp[n] = 0;
        Pgp[n] = 0;
        ccVu0ClearVector( Pos[n] );
    }
}

/*
================
HellSpecialExpress::Init
================
*/
void HellSpecialExpress::Init( float *pos, HeDataSet *dataSet )
{
    int n;
    float tmpPos[4];
    float tmpRot[4];
    float tmpMat[4][4];
    float Rot;
    float REflg;
    ccClutChunk *NewClt;
    ccClutChunk *OldClt;

    sceVu0CopyVector( Spoint1, pos );
    sceVu0CopyVector( Spoint2, pos );
    sceVu0CopyVector( Spoint3, pos );
    sceVu0CopyVector( Spoint4, pos );
    cameraGetRot( tmpRot, camID );
    REflg = 1.2f;
    if ( dataSet->KyviaLV == 3 )
    {
        REflg = -2.0f;
    }

    sceVu0UnitMatrix( tmpMat );
    ccVu0ClearVector( tmpPos );
    tmpPos[1] = REflg * 800.0f;
    Rot = tmpRot[2];
    Rot += ccRandF( 0.5f ) + PI;
    if ( Rot > PI )
    {
        Rot -= PI * 2.0f;
    }
    if ( Rot < -PI )
    {
        Rot += PI * 2.0f;
    }
    sceVu0RotMatrixZ( tmpMat, tmpMat, Rot );
    sceVu0RotMatrixX( tmpMat, tmpMat, ccRandF( 0.2f ) );
    sceVu0ApplyMatrix( tmpPos, tmpMat, tmpPos );
    tmpPos[2] += 200.0f;
    if ( dataSet->KyviaLV == 2 )
    {
        tmpPos[2] += 300.0f;
    }
    sceVu0AddVector( Spoint3, Spoint4, tmpPos );

    sceVu0UnitMatrix( tmpMat );
    ccVu0ClearVector( tmpPos );
    tmpPos[1] = REflg * 800.0f;
    Rot = tmpRot[2];
    Rot += ccRandF( 0.5f ) + PI;
    if ( Rot > PI )
    {
        Rot -= PI * 2.0f;
    }
    if ( Rot < -PI )
    {
        Rot += PI * 2.0f;
    }
    sceVu0RotMatrixZ( tmpMat, tmpMat, Rot );
    sceVu0RotMatrixX( tmpMat, tmpMat, ccRandF( 0.2f ) );
    sceVu0ApplyMatrix( tmpPos, tmpMat, tmpPos );
    tmpPos[2] += 200.0f;
    if ( dataSet->KyviaLV == 2 )
    {
        tmpPos[2] += 200.0f;
    }
    sceVu0AddVector( Spoint2, Spoint3, tmpPos );

    sceVu0UnitMatrix( tmpMat );
    ccVu0ClearVector( tmpPos );
    tmpPos[1] = REflg * 800.0f;
    Rot = tmpRot[2];
    Rot += ccRandF( 0.5f ) + PI;
    if ( Rot > PI )
    {
        Rot -= PI * 2.0f;
    }
    if ( Rot < -PI )
    {
        Rot += PI * 2.0f;
    }
    sceVu0RotMatrixZ( tmpMat, tmpMat, Rot );
    sceVu0RotMatrixX( tmpMat, tmpMat, ccRandF( 0.2f ) );
    sceVu0ApplyMatrix( tmpPos, tmpMat, tmpPos );
    tmpPos[2] -= 200.0f;
    sceVu0AddVector( Spoint1, Spoint2, tmpPos );

    sceVu0UnitMatrix( tmpMat );
    ccVu0ClearVector( tmpPos );
    tmpPos[1] = 1600.0f;
    tmpPos[2] = ( 1.0f - REflg ) * 300.0f + 100.0f;
    sceVu0RotMatrixZ( tmpMat, tmpMat, tmpRot[2] );
    sceVu0ApplyMatrix( tmpPos, tmpMat, tmpPos );
    sceVu0AddVector( targetCamPos, Spoint4, tmpPos );

    for ( n = 0; n < 5; n++ )
    {
        ActProccess[n] = 1;
    }
    EndCount = 70;
    SoulNum = 3;
    ccsc = ccStream::GetCCSAdrs( "xeffect" );
    BungAnm = new ccAnm;
    BungAnm->SetAnm( ccsc, "ANM_ex31lhit", 0 );
    NewClt = (ccClutChunk *)ccsc->GetChunkAdrsF( "CLT_exx004c1", 0 );
    OldClt = (ccClutChunk *)ccsc->GetChunkAdrsF( "CLT_exx004", 0 );
    BungAnm->ChangeClut( NewClt, OldClt );
    sceVu0CopyVector( BungPos, Spoint4 );
    BungScale[2] = 8.0f;
    BungScale[1] = 8.0f;
    BungScale[0] = 8.0f;
    for ( n = 0; n < SoulNum; n++ )
    {
        Sgp[n] = new ccParticleGenerator( &MissileSmokeGenerator[18], &MissileSmokeForceField[13], 0, 0, 0 );
        Sgp[n]->SyncPos( Pos[n] );
        Sgp[n]->SetDistSW( 0 );
        startParticleGenerator( Sgp[n] );
        Kgp[n] = new ccParticleGenerator( &MissileSmokeGenerator[19], &MissileSmokeForceField[13], 0, 0, 0 );
        Kgp[n]->SyncPos( Pos[n] );
        Kgp[n]->SetDistSW( 0 );
        startParticleGenerator( Kgp[n] );
        Pgp[n] = new ccParticleGenerator( &MissileSmokeGenerator[21], &MissileSmokeForceField[17], 0, 0, 0 );
        Pgp[n]->SyncPos( Pos[n] );
        Pgp[n]->SetDistSW( 0 );
        startParticleGenerator( Pgp[n] );
    }
    Ogp = new ccParticleGenerator( &MissileSmokeGenerator[20], &MissileSmokeForceField[16], 0, 0, 0 );
    Ogp->SyncPos( Pos[SoulNum - 1] );
    Ogp->SetDistSW( 0 );
    startParticleGenerator( Ogp );
    m_bEnabled = 1;
    time[1] = -0.3f;
    time[2] = -0.6f;
    if ( dataSet )
    {
        HellDataSet = *dataSet;
    }
    ccSetBossBlurColor( HellDataSet.blur, 0x65808080 );
    ccSetBossBlurScale( HellDataSet.blur, 1.01f );
    HellDataSet.bossCam->SetMode( 5, 0.0f, 0, 0 );
    HellAct = 0;
    HellCou = 0;
}

/*
================
HellSpecialExpress::~HellSpecialExpress
================
*/
HellSpecialExpress::~HellSpecialExpress()
{
    if ( BungAnm )
    {
        delete BungAnm;
    }
}

/*
================
HellSpecialExpress::HellStartScene
================
*/
#ifdef NON_MATCHING // 00469950 HellStartScene__18HellSpecialExpressFv
int HellSpecialExpress::HellStartScene()
{
    ccParticleGenerator *gp;
    float damy[4];

    switch ( HellAct )
    {
    case 0:
        ccVu0ClearVector( damy );
        gp = new ccParticleGenerator( &MissileSmokeGenerator[26], &MissileSmokeForceField[19], &MissileSmokeForceField[20], 0, 0 );
        sceVu0CopyVector( gp->pos, Spoint1 );
        gp->distSW = 0;
        startParticleGenerator( gp );
        gp = new ccParticleGenerator( &MissileSmokeGenerator[27], &MissileSmokeForceField[10], &MissileSmokeForceField[21], 0, 0 );
        sceVu0CopyVector( gp->pos, Spoint1 );
        gp->distSW = 0;
        startParticleGenerator( gp );
        damy[2] = 200.0f;
        Spline( Pos[0], Spoint1, Spoint1, Spoint2, Spoint3, time[0] );
        sceVu0AddVector( damy, Pos[0], damy );
        HellDataSet.bossCam->SetFreeCamPosView( targetCamPos, damy );
        HellAct++;
        break;
    case 1:
        HellCou++;
        if ( HellCou == 90 )
        {
            HellAct++;
            HellCou = 0;
            gp = new ccParticleGenerator( &MissileSmokeGenerator[28], 0, 0, 0, 0 );
            sceVu0CopyVector( gp->pos, Spoint1 );
            gp->distSW = 0;
            startParticleGenerator( gp );
        }
        break;
    case 2:
        return 1;
    default:
        return 1;
    }
    return 0;
}
#endif

/*
================
HellSpecialExpress::Draw
================
*/
void HellSpecialExpress::Draw()
{
    unsigned int abgr;
    float scale;
    float damy[4];
    int num;
    ccParticleGenerator *gp;
    int n;

    ccVu0ClearVector( damy );
    if ( HellStartScene() )
    {
        if ( BungStartFlg == 0 )
        {
            for ( num = 0; num < SoulNum; num++ )
            {
                if ( time[num] >= 0.0f )
                {
                    if ( time[num] > 1.0f )
                    {
                        time[num] = 0.0f;
                        ActProccess[num]++;
                    }
                    switch ( ActProccess[num] )
                    {
                    case 1:
                        Spline( Pos[num], Spoint1, Spoint1, Spoint2, Spoint3, time[num] );
                        break;
                    case 2:
                        Spline( Pos[num], Spoint1, Spoint2, Spoint3, Spoint4, time[num] );
                        break;
                    case 3:
                        Spline( Pos[num], Spoint2, Spoint3, Spoint4, Spoint4, time[num] );
                        break;
                    case 4:
                        if ( num == 0 )
                        {
                            ActProccess[num]++;
                            gp = new ccParticleGenerator( &MissileSmokeGenerator[22], &MissileSmokeForceField[9], 0, 0, 0 );
                            sceVu0CopyVector( gp->pos, Spoint4 );
                            gp->distSW = 0;
                            startParticleGenerator( gp );
                        }
                        if ( num == SoulNum - 1 )
                        {
                            abgr = HellDataSet.blur->m_abgr;
                            if ( abgr >= 0x50808080 )
                            {
                                abgr -= 0x1000000;
                            }
                            ccSetBossBlurColor( HellDataSet.blur, abgr );
                            if ( EndCount-- <= 0 && HellDataSet.blur->m_abgr < 0x60808081 )
                            {
                                ccParticleGenerator *gp;

                                BungStartFlg = 1;
                                gp = new ccParticleGenerator( &MissileSmokeGenerator[23], &MissileSmokeForceField[9], &MissileSmokeForceField[17], 0, 0 );
                                sceVu0CopyVector( gp->pos, Spoint4 );
                                gp->distSW = 0;
                                startParticleGenerator( gp );
                                gp = new ccParticleGenerator( &MissileSmokeGenerator[24], &MissileSmokeForceField[13], &MissileSmokeForceField[18], 0, 0 );
                                sceVu0CopyVector( gp->pos, Spoint4 );
                                gp->distSW = 0;
                                startParticleGenerator( gp );
                                gp = new ccParticleGenerator( &MissileSmokeGenerator[25], &MissileSmokeForceField[17], 0, 0, 0 );
                                sceVu0CopyVector( gp->pos, Spoint4 );
                                gp->distSW = 0;
                                startParticleGenerator( gp );
                                if ( HellDataSet.cbFunc )
                                {
                                    HellDataSet.cbFunc( HellDataSet.target );
                                }
                                if ( ccCheckParticleGenerator( Ogp ) )
                                {
                                    Ogp->ParticleKill();
                                    Ogp = 0;
                                }
                                for ( n = 0; n < SoulNum; n++ )
                                {
                                    if ( ccCheckParticleGenerator( Sgp[n] ) )
                                    {
                                        Sgp[n]->ParticleKill();
                                        Sgp[n] = 0;
                                    }
                                    if ( ccCheckParticleGenerator( Kgp[n] ) )
                                    {
                                        Kgp[n]->ParticleKill();
                                        Kgp[n] = 0;
                                    }
                                    if ( ccCheckParticleGenerator( Pgp[n] ) )
                                    {
                                        Pgp[n]->ParticleKill();
                                        Pgp[n] = 0;
                                    }
                                }
                            }
                        }
                        break;
                    }
                    if ( num == 0 )
                    {
                        damy[2] = 200.0f;
                        sceVu0AddVector( damy, Pos[0], damy );
                        HellDataSet.bossCam->SetFreeCamPosView( targetCamPos, damy );
                    }
                }
                if ( ActProccess[num] < 4 )
                {
                    time[num] += 0.02f;
                }
            }
        }
        else
        {
            BungAnm->SetMatrix_PosRotXYZScale( BungPos, BungRot, BungScale );
            if ( BungAnm->AnimateForward() )
            {
                abgr = HellDataSet.blur->m_abgr;
                scale = HellDataSet.blur->m_scale;
                if ( scale >= 1.0f )
                {
                    scale -= 0.001f;
                    ccSetBossBlurScale( HellDataSet.blur, scale );
                }
                if ( abgr >= 0x30808080 )
                {
                    abgr -= 0x1000000;
                    ccSetBossBlurColor( HellDataSet.blur, abgr );
                }
                else
                {
                    ccSetBossBlurScale( HellDataSet.blur, 1.0f );
                    m_bEnabled = 0;
                    HellDataSet.bossCam->SetMode( 6, 0.0f, 0, 0 );
                }
            }
            else
            {
                BungAnm->Draw();
                BungAnm->Draw();
                damy[0] = 20.0f;
                damy[1] = 20.0f;
                damy[2] = 40.0f;
                HellDataSet.bossCam->QuakeCam( damy );
            }
        }
    }
}

/*
================
HellSpecialExpress::Spline
================
*/
void HellSpecialExpress::Spline( float *pos, float *p1, float *p2, float *p3, float *p4, float time )
{
    float b1;
    float b2;
    float b3;
    float b4;
    float T3;
    float T2;

    T2 = time * time;
    T3 = time * T2;
    b1 = T3 * -0.5f + T2 - time * 0.5f;
    b2 = T3 * 1.5f + T2 * -2.5f + 1.0f;
    b3 = time * 0.5f + ( T3 * -1.5f + T2 * 2.0f );
    b4 = T3 * 0.5f - T2 * 0.5f;
    pos[0] = p1[0] * b1 + p2[0] * b2 + p3[0] * b3 + p4[0] * b4;
    pos[1] = p1[1] * b1 + p2[1] * b2 + p3[1] * b3 + p4[1] * b4;
    pos[2] = p1[2] * b1 + p2[2] * b2 + p3[2] * b3 + p4[2] * b4;
    pos[3] = 1.0f;
}

/*
================
ccBossEffDead::~ccBossEffDead
================
*/
ccBossEffDead::~ccBossEffDead()
{

}

/*
================
ccBossEffDead::Draw
================
*/
void ccBossEffDead::Draw()
{
    switch ( EffStep )
    {
    case 1:
    {
        ccParticleGenerator *gp;

        EffStep++;
        gp = new ccParticleGenerator( &BossDeadGenerator[0], &BossDeadForceField[0], &BossDeadForceField[1], 0, 0 );
        Pos[2] += 220.0f;
        gp->SetDistSW( 0 );
        sceVu0CopyVector( gp->pos, Pos );
        startParticleGenerator( gp );
        ccSeOnNote( 0x38, 0x38 );
        break;
    }
    case 2:
        if ( EffCount++ == 35 )
        {
            ccParticleGenerator *gp;

            EffStep++;
            gp = new ccParticleGenerator( &BossDeadGenerator[1], &BossDeadForceField[6], 0, 0, 0 );
            Pos[2] += 20.0f;
            gp->SetDistSW( 0 );
            sceVu0CopyVector( gp->pos, Pos );
            startParticleGenerator( gp );
            EffCount = 0;
            ccSeOnNote( 0x68, 0x24 );
        }
        break;
    case 3:
        if ( EffCount++ == 60 )
        {
            ccParticleGenerator *gp;

            EffStep++;
            gp = new ccParticleGenerator( &BossDeadGenerator[1], &BossDeadForceField[3], &BossDeadForceField[2], 0, 0 );
            Pos[2] += 20.0f;
            gp->SetDistSW( 0 );
            sceVu0CopyVector( gp->pos, Pos );
            startParticleGenerator( gp );
            EffCount = 0;
        }
        break;
    case 4:
        if ( EffCount++ == 20 )
        {
            EffStep++;
            Pgp = new ccParticleGenerator( &BossDeadGenerator[2], &BossDeadForceField[4], &BossDeadForceField[2], &BossDeadForceField[5], 0 );
            Pos[2] += 20.0f;
            Pgp->SetDistSW( 0 );
            sceVu0CopyVector( Pgp->pos, Pos );
            startParticleGenerator( Pgp );
        }
        break;
    case 5:
        if ( !ccCheckParticleGenerator( Pgp ) )
        {
            m_bEnabled = 0;
        }
        break;
    }
}

/*
================
ccBossEffCinemaFade::ccBossEffCinemaFade
================
*/
#ifdef NON_MATCHING // 0046a7e0 __ct__19ccBossEffCinemaFadeFP13CinemaDataSet
ccBossEffCinemaFade::ccBossEffCinemaFade( CinemaDataSet *Data )
{
    Clear();
    Init( Data );
    m_name = new ccMask( 128, 0 );
    m_name->layer = m_layer;
    m_texTransparency = 0.0f;
    m_drawNameFlag = 0;
    m_cinemaName = 0;
}
#endif

/*
================
ccBossEffCinemaFade::SetupSkillName
================
*/
#ifdef NON_MATCHING // 0046a8c0 SetupSkillName__19ccBossEffCinemaFadeFP17CINEMASKILLNAME_T
void ccBossEffCinemaFade::SetupSkillName( CINEMASKILLNAME_T *c )
{
    int field;
    char *ccsName;

    if ( c )
    {
        field = game->field;
        switch ( field )
        {
        case 9:
            ccsName = "x01";
            break;
        case 10:
            ccsName = "x02";
            break;
        case 11:
            ccsName = "x03";
            break;
        case 12:
            ccsName = "x04";
            break;
        default:
            ccsName = c->ccsName;
            break;
        }
        m_name->SetTex( ccsName, c->texName, 1 );
        m_texTransparency = 0.0f;
        m_drawNameFlag = 1;
        m_cinemaName = c;
    }
}
#endif

/*
================
ccBossEffCinemaFade::CinemaOn
================
*/
#ifdef NON_MATCHING // 0046a9b0 CinemaOn__19ccBossEffCinemaFadeFi
void ccBossEffCinemaFade::CinemaOn( int skillID )
{
    CINEMASKILLNAME_T *c;

    if ( skillID < 0 || skillID > 60 )
    {
        c = 0;
    }
    else
    {
        c = &_g_cinemaSkillName[skillID];
        if ( game->field < 9 || game->field > 12 )
        {
            if ( c->ccsName == 0 || c->texName == 0 )
            {
                c = 0;
            }
        }
    }
    if ( c )
    {
        SetupSkillName( c );
    }
    CineMode = 2;
}
#endif

/*
================
ccBossEffCinemaFade::CinemaOff
================
*/
void ccBossEffCinemaFade::CinemaOff()
{
    CineMode = 4;
}

/*
================
ccBossEffCinemaFade::Init
================
*/
#ifdef NON_MATCHING // 0046aa80 Init__19ccBossEffCinemaFadeFP13CinemaDataSet
void ccBossEffCinemaFade::Init( CinemaDataSet * )
{
    int i;

    m_layer = new ccLayer;
    m_layer->Init( 241, sysLayer.view );
    m_layer->SetViewFrame( 0.0f, 0.0f, 512.0f, 384.0f );
    scfade = new ccScFade[2];
    for ( i = 0; i < 2; i++ )
    {
        scfade[i].Init();
        scfade[i].layer = m_layer;
    }
    CinemaHight = 30;
    CinemaData.TopX = 0.0f;
    CinemaData.TopY = 0.0f;
    CinemaData.BotX = 0.0f;
    CinemaData.BotY = 354.0f;
    NowCinemaData.TopX = 0.0f;
    NowCinemaData.TopY = (float)CinemaHight;
    NowCinemaData.BotX = 0.0f;
    NowCinemaData.BotY = (float)-CinemaHight;
    m_bEnabled = 1;
}
#endif

/*
================
ccBossEffCinemaFade::Clear
================
*/
inline void ccBossEffCinemaFade::Clear()
{
    m_layer = 0;
    scfade = 0;
    CineMode = 0;
    CinemaHight = 0;
}

/*
================
ccBossEffCinemaFade::~ccBossEffCinemaFade
================
*/
ccBossEffCinemaFade::~ccBossEffCinemaFade()
{
    if ( m_layer )
    {
        delete m_layer;
    }
    if ( scfade )
    {
        delete[] scfade;
    }
    Clear();
    delete m_name;
}

/*
================
ccBossEffCinemaFade::Draw
================
*/
#ifdef NON_MATCHING // 0046ad10 Draw__19ccBossEffCinemaFadeFv OPEN: 36 of 403 words, register/schedule: float compare and constant load order (uninit sets reach 12)
void ccBossEffCinemaFade::Draw()
{
    int i;
    int Color;
    int flg;
    ccMask *n;

    if ( m_drawNameFlag )
    {
        n = m_name;
        n->transp = m_texTransparency;
        SetSpriteUV( n, 0, m_cinemaName->nameIndex * 20 );
        SetSpriteDrawSizeInt( n, 256, 20 );
        SetSpriteSrcSize( n, 256, 20 );
        n->dx = 128.0f;
        n->dy = 10.0f;
        n->MakePacket( 0, 1 );
        n->SendPacket();
    }
    flg = 0;
    Color = 0x80000000;
    switch ( CineMode )
    {
    case 0:
        m_drawNameFlag = 0;
        break;
    case 1:
        flg = 1;
        scfade[0].EntryFlash( flg, Color, 0.0f, CinemaData.TopY, 512.0f, (float)CinemaHight );
        scfade[1].EntryFlash( flg, Color, 0.0f, CinemaData.BotY, 512.0f, (float)CinemaHight );
        if ( m_texTransparency < 1.0f )
        {
            float t;

            t = m_texTransparency + 0.06666667f;
            if ( t >= 1.0f )
            {
                t = 1.0f;
            }
            m_texTransparency = t;
        }
        break;
    case 2:
        CineMode = 3;
        flg = 1;
        scfade[0].EntryFlash( flg, Color, 0.0f, tempDat.TopY, 512.0f, (float)CinemaHight );
        scfade[1].EntryFlash( flg, Color, 0.0f, tempDat.BotY, 512.0f, (float)CinemaHight );
        break;
    case 3:
        if ( 0.0f != NowCinemaData.TopY )
        {
            NowCinemaData.TopY = NowCinemaData.TopY / 1.5f;
            if ( fabs( NowCinemaData.TopY ) < 1.0 )
            {
                NowCinemaData.TopY = 0.0f;
            }
            flg++;
        }
        tempDat.TopY = CinemaData.TopY - NowCinemaData.TopY;
        if ( 0.0f != NowCinemaData.BotY )
        {
            NowCinemaData.BotY = NowCinemaData.BotY / 1.5f;
            if ( fabs( NowCinemaData.BotY ) < 1.0 )
            {
                NowCinemaData.BotY = 0.0f;
            }
            flg++;
        }
        tempDat.BotY = CinemaData.BotY - NowCinemaData.BotY;
        scfade[0].EntryFlash( 1, Color, 0.0f, tempDat.TopY, 512.0f, (float)CinemaHight );
        scfade[1].EntryFlash( 1, Color, 0.0f, tempDat.BotY, 512.0f, (float)CinemaHight );
        if ( flg == 0 )
        {
            CineMode = 1;
            NowCinemaData.TopY = (float)CinemaHight;
            NowCinemaData.BotY = (float)-CinemaHight;
        }
        break;
    case 4:
        flg = 1;
        CineMode = 5;
        scfade[0].EntryFlash( flg, Color, 0.0f, tempDat.TopY, 512.0f, (float)CinemaHight );
        scfade[1].EntryFlash( flg, Color, 0.0f, tempDat.BotY, 512.0f, (float)CinemaHight );
        break;
    case 5:
        if ( m_texTransparency > 0.0f )
        {
            float t;

            t = m_texTransparency - 0.06666667f;
            if ( t <= 0.0f )
            {
                t = 0.0f;
            }
            m_texTransparency = t;
        }
        if ( 0.0f != NowCinemaData.TopY )
        {
            NowCinemaData.TopY = NowCinemaData.TopY / 1.5f;
            if ( fabs( NowCinemaData.TopY ) < 1.0 )
            {
                NowCinemaData.TopY = 0.0f;
            }
            flg++;
        }
        tempDat.TopY = CinemaData.TopY - ( (float)CinemaHight - NowCinemaData.TopY );
        if ( 0.0f != NowCinemaData.BotY )
        {
            NowCinemaData.BotY = NowCinemaData.BotY / 1.5f;
            if ( fabs( NowCinemaData.BotY ) < 1.0 )
            {
                NowCinemaData.BotY = 0.0f;
            }
            flg++;
        }
        tempDat.BotY = CinemaData.BotY + ( (float)CinemaHight + NowCinemaData.BotY );
        scfade[0].EntryFlash( 1, Color, 0.0f, tempDat.TopY, 512.0f, (float)CinemaHight );
        scfade[1].EntryFlash( 1, Color, 0.0f, tempDat.BotY, 512.0f, (float)CinemaHight );
        if ( flg == 0 )
        {
            NowCinemaData.TopY = (float)CinemaHight;
            NowCinemaData.BotY = (float)-CinemaHight;
            CineMode = 0;
        }
        break;
    case 6:
        m_bEnabled = 0;
        break;
    }
    for ( i = 0; i < 2; i++ )
    {
        scfade[i].SendPacket();
    }
}
#endif

/*
================
ccBossEffWaveShock::~ccBossEffWaveShock
================
*/
ccBossEffWaveShock::~ccBossEffWaveShock()
{
    delete anm;
}

/*
================
ccBossEffWaveShock::Draw
================
*/
void ccBossEffWaveShock::Draw()
{
    int ret;
    float s[4];

    s[0] = s[1] = s[2] = scale * 5.0f;
    s[3] = 1.0f;
    ret = anm->AnimateForward();
    anm->SetMatrix_PosRotZYXScale( pos, dirc, s );
    anm->Draw();
    if ( ret )
    {
        m_bEnabled = 0;
    }
}

/*
================
ccBossEffNeedle::ccBossEffNeedle
================
*/
#ifdef NON_MATCHING // 0046b4a0 __ct__15ccBossEffNeedleFPffffisss OPEN: 8 of 153 words, register/schedule: t1/t2/ccsc/ndl/i take s0-s2 in another order
ccBossEffNeedle::ccBossEffNeedle( float *p, float l, float v, float a, int n, short t1, short t2, short  )
{
    NEEDLE_T *ndl;
    float dirc[4];
    int i;
    ccStream *ccsc;

    ccsc = ccStream::GetCCSAdrs( "xeffect" );
    sceVu0CopyVector( pos, p );
    velocity = v;
    length = l;
    transparency = a;
    trans1 = ( 1.0f - a ) / t1;
    trans2 = t2;
    trans3 = -1.0f / t2;
    needleNum = n;
    breturn = 0;
    ndl = new NEEDLE_T[n];
    needle = ndl;
    for ( i = 0; i < n; i++ )
    {
        ndl->needle = new ccObj( (ccObjChunk *)ccsc->GetChunk( "OBJ_ex71body2" ) );
        dirc[0] = ccRandF( PI );
        dirc[1] = ccRandF( PI );
        dirc[2] = ccRandF( PI );
        dirc[3] = 1.0f;
        sceVu0CopyVector( ndl->dirc, dirc );
        ndl++;
    }
    actProccess = 0;
    m_bEnabled = 1;
}
#endif

/*
================
ccBossEffNeedle::~ccBossEffNeedle
================
*/
ccBossEffNeedle::~ccBossEffNeedle()
{
    NEEDLE_T *ndl;
    int nmax;
    int i;

    ndl = needle;
    nmax = needleNum;
    for ( i = 0; i < nmax; i++ )
    {
        delete ndl->needle;
        ndl++;
    }
    delete[] needle;
}

/*
================
ccBossEffNeedle::Draw
================
*/
void ccBossEffNeedle::Draw()
{
    short t2;
    float alpha;
    float t1;
    float t3;
    float len;
    float mat[4][4];
    int i;
    int nmax;
    NEEDLE_T *ndl;

    nmax = needleNum;
    alpha = transparency;
    t1 = trans1;
    t3 = trans3;
    len = length / 200.0f;
    t2 = trans2;
    if ( len < 0.0f )
    {
        len = 0.0f;
    }
    ndl = needle;
    ccDrawEnv::active->SetFogBlend( 75.0f, 0 );
    for ( i = 0; i < nmax; i++ )
    {
        sceVu0UnitMatrix( mat );
        mat[0][0] = 0.5f;
        mat[1][1] = 0.5f;
        mat[2][2] = len;
        sceVu0RotMatrixX( mat, mat, -PI / 2.0f );
        sceVu0RotMatrixX( mat, mat, ndl->dirc[0] );
        sceVu0RotMatrixY( mat, mat, ndl->dirc[1] );
        sceVu0RotMatrixZ( mat, mat, ndl->dirc[2] );
        sceVu0TransMatrix( mat, mat, pos );
        ccSetCoordMatrix( ndl->needle, mat );
        ndl->needle->SetTransparency( alpha );
        ndl->needle->Draw( 1.0f );
        ndl++;
    }
    ccDrawEnv::active->ResetFogBlend();
    switch ( actProccess )
    {
    case 0:
        length += velocity;
        alpha += t1;
        if ( alpha >= 1.0f )
        {
            ccSeOn3D( 231, pos );
            alpha = 1.0f;
            actProccess++;
        }
        break;
    case 1:
        if ( t2-- <= 0 )
        {
            actProccess++;
        }
        break;
    case 2:
        length -= velocity;
        alpha += t3;
        if ( alpha <= 0.0f )
        {
            m_bEnabled = 0;
        }
        break;
    }
    transparency = alpha;
    trans2 = t2;
}

/*
================
ccBossEffMeteoSworm::ccBossEffMeteoSworm
================
*/
ccBossEffMeteoSworm::ccBossEffMeteoSworm( float *sp, float *ep, int n, float radius, float v, float (*syncPos)[4] )
{
    ccStream *ccsc;
    float rad;
    float posP[4];
    float tposP[4];
    float tpos[4];
    float offset[4];
    int i;
    METEO_T *meteo;
    float mat[4][4];
    ccOmniLight *light;

    ccsc = ccStream::GetCCSAdrs( "particle" );
    meteo = new METEO_T[n];
    m_meteoNum = n;
    m_meteoTbl = meteo;
    m_syncPos = syncPos;
    for ( i = 0; i < n - 1; i++ )
    {
        ccTransPosW2P( posP, sp );
        ccTransPosW2P( tposP, ep );
        sceVu0UnitMatrix( mat );
        ccVu0ClearVector( offset );
        rad = ccRandF( PI );
        offset[0] = ccRandF( radius );
        sceVu0TransMatrix( mat, mat, offset );
        sceVu0RotMatrixZ( mat, mat, rad );
        ccVu0ClearVector( offset );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( tposP, tposP, offset );
        ccTransPosP2W( tpos, tposP );
        meteo->meteo.Init( sp, tpos, v, 0, fabs( ccRandF( 2.0f ) ) + 2.0 );
        meteo->interval = ( ccRand() & 0x1f ) + 0x1f;
        meteo->enabled = 0;
        meteo->bSEOn = 0;
        meteo->pad = 0;
        meteo++;
    }
    meteo->meteo.Init( sp, ep, v, 0, 3.0f );
    meteo->interval = 0x1f;
    meteo->enabled = 0;
    meteo->bSEOn = 0;
    meteo->pad = 0;
    m_syncPos = syncPos;
    light = new ccOmniLight;
    ccSetColor( light->color, 0x80ffffff, 1.0f );
    light->intensity = 1.0f;
    light->farDownStart = 0.0f;
    light->SetFarDownEnd( 500.0f );
    light->SetTransMatrix( sp );
    cc3d->lightGrp.AddGrp( light );
    m_light = light;
    m_bEnabled = 1;
    m_camStatus = 0;
    ccVu0ClearVector( m_camPos );
    ccVu0ClearVector( m_camView );
}

/*
================
ccBossEffMeteoSworm::METEO_T::~METEO_T
================
*/
inline ccBossEffMeteoSworm::METEO_T::~METEO_T()
{
}

/*
================
ccBossEffMeteoSworm::METEO_T::METEO_T
================
*/
inline ccBossEffMeteoSworm::METEO_T::METEO_T()
{
}

/*
================
ccBossEffMeteoSworm::~ccBossEffMeteoSworm
================
*/
ccBossEffMeteoSworm::~ccBossEffMeteoSworm()
{
    if ( m_meteoNum < 2 )
    {
        delete m_meteoTbl;
    }
    else
    {
        delete[] m_meteoTbl;
    }
    if ( m_light )
    {
        ccDelLight( m_light );
        delete m_light;
        m_light = 0;
    }
}

/*
================
ccBossEffMeteoSworm::Draw
================
*/
#ifdef NON_MATCHING // 0046c090 Draw__19ccBossEffMeteoSwormFv
void ccBossEffMeteoSworm::Draw()
{
    float pos[4];
    int i;
    int n;
    METEO_T *meteo;
    int alldie;
    int unborn;

    n = m_meteoNum;
    meteo = m_meteoTbl;
    alldie = 1;
    unborn = 0;
    for ( i = 0; i < n; i++ )
    {
        if ( meteo->interval-- < 1 )
        {
            meteo->enabled = 1;
            if ( meteo->meteo.m_endFlag == 0 )
            {
                alldie = 0;
                meteo->meteo.Move();
                meteo->meteo.Draw();
                if ( i == n - 1 )
                {
                    if ( m_light )
                    {
                        m_light->SetTransMatrix( meteo->meteo.m_pos );
                    }
                    if ( m_syncPos )
                    {
                        sceVu0CopyVector( pos, meteo->meteo.m_pos );
                        pos[2] += 200.0f;
                        sceVu0CopyVector( *m_syncPos, pos );
                    }
                }
                if ( meteo->bSEOn == 0 )
                {
                    meteo->bSEOn = 1;
                    if ( ( i & 7 ) == 0 )
                    {
                        ccSeOn( 57 );
                    }
                }
            }
            else if ( i == n - 1 && m_light )
            {
                ccDelLight( m_light );
                delete m_light;
                m_light = 0;
            }
        }
        else
        {
            unborn = 1;
        }
        meteo++;
    }
    if ( !unborn && alldie )
    {
        m_bEnabled = 0;
    }
}
#endif

/*
================
ccBossEffMeteo2::~ccBossEffMeteo2
================
*/
ccBossEffMeteo2::~ccBossEffMeteo2()
{
    delete m_anmFire;
    delete m_cmpLight;
}

/*
================
ccBossEffMeteo2::Init
================
*/
void ccBossEffMeteo2::Init( float *sp, float *ep, float v, int (*cbFunc)(float *), float accel )
{
    float posP[4];
    float tposP[4];
    float mat[4][4];
    float targetDist;
    float tan;
    float targetDirc;

    m_ccsc = ccStream::GetCCSAdrs( "particle" );
    m_endHeight = ep[2];
    m_endFlag = 0;
    m_cbFunc = cbFunc;
    sceVu0CopyVector( m_pos, sp );
    ccTransPosW2P( posP, sp );
    ccTransPosW2P( tposP, ep );
    targetDirc = ccGetDirc( posP, tposP );
    targetDist = ccGetDist( posP, tposP );
    tan = atan2f( posP[2] - tposP[2], targetDist );
    if ( tan < -PI )
    {
        tan += PI * 2.0f;
    }
    if ( tan > PI )
    {
        tan -= PI * 2.0f;
    }
    m_dirc[0] = 0.0f;
    m_dirc[1] = tan;
    m_dirc[2] = targetDirc;
    m_dirc[3] = 1.0f;
    ccVu0ZeroVector( m_velocity );
    m_velocity[0] = v;
    m_velocity[3] = 1.0f;
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixY( mat, mat, tan );
    sceVu0RotMatrixZ( mat, mat, targetDirc );
    sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
    sceVu0ApplyMatrix( m_velocity, mat, m_velocity );
    ccVu0ClearVector( m_accel );
    if ( accel > 0.0f )
    {
        m_accel[0] = accel;
        sceVu0ApplyMatrix( m_accel, mat, m_accel );
    }
    m_anmFire = new ccAnm;
    m_anmFire->SetAnm( m_ccsc, "ANM_x300", 0 );
    m_cmpLight = new ccClump( (ccClumpChunk *)m_ccsc->GetChunk( "CMP_x100" ) );
    m_rotLight = 0.0f;
}

/*
================
ccBossEffMeteo2::Draw
================
*/
#ifdef NON_MATCHING // 0046c600 Draw__15ccBossEffMeteo2Fv
void ccBossEffMeteo2::Draw()
{
    float mat[4][4];
    ccAnm *anm;
    int anmEnd;

    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixY( mat, mat, m_rotLight );
    sceVu0RotMatrixZ( mat, mat, PI / 2.0f );
    sceVu0RotMatrixY( mat, mat, m_dirc[1] );
    sceVu0RotMatrixZ( mat, mat, m_dirc[2] );
    sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
    sceVu0TransMatrix( mat, mat, m_pos );
    anm = m_anmFire;
    anmEnd = anm->AnimateForward();
    ccSetCoordMatrix( anm, mat );
    anm->Draw();
    if ( anmEnd )
    {
        anm->SetAnm( m_ccsc, "ANM_x300", 0 );
    }
    ccSetCoordMatrix( m_cmpLight, mat );
    m_cmpLight->Draw();
    m_rotLight += PI / 30.0f;
    if ( m_rotLight < -PI )
    {
        m_rotLight += PI * 2.0f;
    }
    if ( m_rotLight > PI )
    {
        m_rotLight -= PI * 2.0f;
    }
}
#endif

/*
================
ccBossEffMeteo2::Move
================
*/
#ifdef NON_MATCHING // 0046c800 Move__15ccBossEffMeteo2Fv
void ccBossEffMeteo2::Move()
{
    float posP[4];
    float r[4];
    float spd[4];
    float pos[4];

    ccTransPosW2P( posP, m_pos );
    sceVu0AddVector( posP, posP, m_velocity );
    ccTransPosP2W( m_pos, posP );
    sceVu0AddVector( m_velocity, m_velocity, m_accel );
    if ( m_pos[2] <= m_endHeight )
    {
        m_endFlag = 1;
        sceVu0CopyVector( pos, m_pos );
        pos[2] = m_endHeight;
        ccVu0ClearVector( r );
        ccVu0ClearVector( spd );
        r[0] = DEG2RAD( -16384 );
        effSmokeRock( pos, r, 45.0f, 2, 1, -1 );
        spd[2] = 10.0f;
        ccParticleExplode( pos, spd, 5.0f, 1 );
        spd[2] = 15.0f;
        ccParticleExplode( pos, spd, 5.0f, 1 );
        ccSeOn3D( 35, pos );
        ccSeOn3D( 40, pos );
    }
}
#endif

/*
================
ccBossEffIceBreak::ccBossEffIceBreak
================
*/
#ifdef NON_MATCHING // 0046c950 __ct__17ccBossEffIceBreakFPff OPEN: 135 of 135 words, size/frame: retail keeps cmpstr[3] in s3 across the ccCoord constructor (frame 144, ours 128); the name argument of the inlined ccClump chunk lookup is loaded late here
ccBossEffIceBreak::ccBossEffIceBreak( float *tPos, float scale )
{
    ccStream *ccsc;
    int n;
    ccParticleForceFieldParam *ff;

    ccsc = ccStream::GetCCSAdrs( "particle" );
    char *cmpstr[4] = { "CMP_x201a", "CMP_x201b", "CMP_x201c", "CMP_x201d" };
    float headPos[4];
    m_scale = scale;
    m_transparency = 0.0f;
    m_count = 0;
    m_proccess = 0;
    sceVu0CopyVector( m_tPos, tPos );
    n = abs( ccRand() );
    m_cmpIce = new ccClump( (ccClumpChunk *)ccsc->GetChunk( cmpstr[3] ) );
    ff = g_IceSmokeForceField;
    sceVu0CopyVector( headPos, tPos );
    headPos[2] = 180.0f;
    m_gp = new ccParticleGenerator( &g_IceSmokeGenerator, ff++, ff++, ff, 0 );
    sceVu0CopyVector( m_gp->pos, headPos );
    headPos[2] += 100.0f;
    sceVu0CopyVector( m_gp->offset, headPos );
    startParticleGenerator( m_gp );
    m_bEnabled = 1;
}
#endif

/*
================
ccBossEffIceBreak::~ccBossEffIceBreak
================
*/
ccBossEffIceBreak::~ccBossEffIceBreak()
{
    delete m_cmpIce;
    if ( m_gp )
    {
        m_gp->ParticleKill();
    }
}

/*
================
ccBossEffIceBreak::Draw
================
*/
#ifdef NON_MATCHING // 0046cc10 Draw__17ccBossEffIceBreakFv OPEN: 128 of 176 words, control flow: loop-exit branch layout and outer vector stack offsets (sp+96/112/128) differ
void ccBossEffIceBreak::Draw()
{
    switch ( m_proccess )
    {
    case 0:
        scFadeDef->EntryFlash( 60, 0x80e0ffff, 0.0f, 0.0f, 512.0f, 384.0f );
        m_count = 0;
        m_proccess++;
        break;
    case 1:
        m_transparency = 1.0f;
        if ( m_count++ == 60 )
        {
            m_gp->ParticleKill();
            m_gp = 0;
            m_proccess++;
            m_count = 0;
        }
        break;
    case 2:
        if ( m_count++ > 59 )
        {
            float tpos[4];
            float r[4];
            float dirc[4];
            int i;

            sceVu0CopyVector( tpos, m_tPos );
            m_proccess++;
            scFadeDef->EntryFlash( 30, 0x80e0ffff, 0.0f, 0.0f, 512.0f, 384.0f );
            tpos[2] += 100.0f;
            ccVu0ZeroVector( r );
            dirc[0] = 0.0f;
            dirc[1] = PI / 2.0f;
            dirc[2] = -PI;
            dirc[3] = -PI / 2.0f;
            for ( i = 0; i < 4; i++ )
            {
                r[2] = dirc[i];
                effIceRock( tpos, r, 50.0f, 0.2f, 10 );
                effIceRock( tpos, r, 25.0f, 1.0f, 5 );
                effIceRock( tpos, r, 10.0f, 5.0f, 1 );
            }
            m_bEnabled = 0;
        }
        break;
    }
    if ( m_proccess == 2 || m_proccess == 1 )
    {
        float pos[4];
        float scale[4];
        float dirc[4];

        ccVu0ZeroVector( dirc );
        scale[0] = scale[1] = scale[2] = m_scale;
        scale[3] = 1.0f;
        sceVu0CopyVector( pos, m_tPos );
        m_cmpIce->SetMatrix_PosRotZYXScale( pos, dirc, scale );
        m_cmpIce->SetTransparency( m_transparency );
        m_cmpIce->Draw();
    }
}
#endif

/*
================
ccBossEffThunder2::ccBossEffThunder2
================
*/
#ifdef NON_MATCHING // 0046ced0 __ct__17ccBossEffThunder2FPffi
ccBossEffThunder2::ccBossEffThunder2( float *pos, float , int type )
{
    ccStream *ccscEff;
    ccStream *ccscPtcl;
    float tpos[4];
    CONNECTION_T *co;
    ccEff *thunder;
    ccClump *bow;
    ccClutChunk *clt;
    int i;

    ccscEff = ccStream::GetCCSAdrs( "xeffect" );
    ccscPtcl = ccStream::GetCCSAdrs( "particle" );
    m_actCount = 0;
    m_actProccess = 0;
    m_eTransparency = 1.0f;
    m_eScale = 0.0f;
    m_anmIndex = 0;
    m_bShock = 0;
    sceVu0CopyVector( m_pos, pos );
    sceVu0CopyVector( tpos, pos );
    sceVu0CopyVector( m_connection[9].pos, tpos );
    tpos[2] = 1000.0f;
    sceVu0CopyVector( m_connection[0].pos, tpos );
    co = m_connection;
    char *cltStr[2] = { "CLT_x012", "CLT_x012c1" };
    clt = (ccClutChunk *)ccscPtcl->GetChunk( cltStr[type] );
    for ( i = 0; i < 10; i++ )
    {
        thunder = new ccEff( (ccEffChunk *)ccscPtcl->GetChunk( "EFF_x011" ), 1 );
        thunder->tex.clutChunk = (ccClutChunk *)ccscPtcl->GetChunk( "CLT_x011c2" );
        bow = new ccClump( (ccClumpChunk *)ccscPtcl->GetChunk( "CMP_x012" ) );
        bow->ChangeClut( clt, (ccClutChunk *)0 );
        co->thunder = thunder;
        co->bow = bow;
        co->index = ccRand() % thunder->patNum;
        co++;
    }
    m_bEnabled = 1;
}
#endif

/*
================
ccBossEffThunder2::~ccBossEffThunder2
================
*/
ccBossEffThunder2::~ccBossEffThunder2()
{
    CONNECTION_T *co;
    int i;

    co = m_connection;
    for ( i = 0; i < 10; i++ )
    {
        delete co->thunder;
        delete co->bow;
        co++;
    }
}

/*
================
ccBossEffThunder2::Draw
================
*/
#ifdef NON_MATCHING // 0046d230 Draw__17ccBossEffThunder2Fv MATCH-PENDING: R1 census, byte-exact but the second loop counter j is invented (retail lists two i; block-scoped or for-scoped i locals shift the s-registers, 35 of 310 words)
void ccBossEffThunder2::Draw()
{
    CONNECTION_T *co;
    CONNECTION_T *nco;
    int i;
    int j;
    float pv[4];
    float rotz;
    float mat[4][4];
    float dist;
    float dist3D;
    float dircZ;
    float spos[4];
    float tposP[4];
    float posP[4];
    float tan;
    int anmIndex;
    ccClump *bow;
    ccEff *thunder;
    float t;

    anmIndex = m_anmIndex;
    sceVu0CopyVector( spos, m_connection[0].pos );
    co = &m_connection[1];
    for ( i = 0; i < 8; i++ )
    {
        pv[0] = ccRandF( 100.0f );
        pv[1] = 0.0f;
        pv[2] = (float)-i * 100.0f - 100.0f;
        pv[3] = 1.0f;
        rotz = ccRandF( PI );
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixZ( mat, mat, rotz );
        sceVu0ApplyMatrix( pv, mat, pv );
        sceVu0AddVector( co->pos, pv, spos );
        co++;
    }
    co = m_connection;
    nco = co + 1;
    {
    for ( j = 0; j < anmIndex; j++ )
    {
        ccTransPosW2P( posP, co->pos );
        ccTransPosW2P( tposP, nco->pos );
        dircZ = ccGetDirc( posP, tposP );
        dist = ccGetDist( posP, tposP );
        dist3D = ccGetDist3D( posP, tposP );
        tan = atan2f( co->pos[2] - nco->pos[2], dist );
        if ( tan < -PI )
        {
            tan += PI * 2.0f;
        }
        if ( tan > PI )
        {
            tan -= PI * 2.0f;
        }
        sceVu0UnitMatrix( mat );
        mat[0][0] = 3.0f;
        mat[1][1] = dist3D * 0.0011111111f;
        mat[2][2] = 3.0f;
        sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
        sceVu0RotMatrixY( mat, mat, tan );
        sceVu0RotMatrixZ( mat, mat, dircZ );
        sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
        sceVu0TransMatrix( mat, mat, co->pos );
        bow = co->bow;
        ccSetCoordMatrix( bow, mat );
        bow->SetTransparency( m_eTransparency );
        bow->Draw();
        tan -= PI / 2.0f;
        if ( tan < -PI )
        {
            tan += PI * 2.0f;
        }
        if ( tan > PI )
        {
            tan -= PI * 2.0f;
        }
        thunder = co->thunder;
        thunder->scaleY = dist3D * 0.025f;
        thunder->scaleX = 3.0f;
        thunder->rotate = tan;
        thunder->transparency = m_eTransparency;
        thunder->Draw( co->pos, ccRand() % co->thunder->patNum );
        co++;
        nco++;
    }
    }
    if ( anmIndex != 9 )
    {
        anmIndex++;
        if ( anmIndex == 9 )
        {
            m_bShock = 1;
        }
    }
    if ( m_bShock == 1 )
    {
        Shock();
        m_bShock = 2;
    }
    else if ( m_bShock >= 2 )
    {
        t = m_eTransparency;
        t -= 0.06666667f;
        if ( t < 0.0f )
        {
            t = 0.0f;
            if ( m_actCount++ == 30 )
            {
                m_bEnabled = 0;
            }
        }
        m_eTransparency = t;
        m_bShock = 3;
    }
    m_anmIndex = anmIndex;
}
#endif

/*
================
ccBossEffThunder2::Shock
================
*/
#ifdef NON_MATCHING // 0046d710 Shock__17ccBossEffThunder2Fv
int ccBossEffThunder2::Shock()
{
    int i;
    float pos[4];
    float rot[4];
    float v;
    float expPos[4];
    float expSpd[4];

    sceVu0CopyVector( pos, m_pos );
    pos[2] = 10.0f;
    effFlareRing( pos, 2 );
    ccVu0ClearVector( rot );
    rot[0] = DEG2RAD( -16384 );
    rot[2] = ccRandF( PI );
    v = 45.0f;
    for ( i = 0; i < 4; i++ )
    {
        effRadiateSomething2( pos, rot, v, 4, 4 );
    }
    sceVu0CopyVector( expPos, pos );
    ccVu0ClearVector( expSpd );
    for ( i = 0; i < 5; i++ )
    {
        expSpd[0] = ccRandF( 10.0f );
        expSpd[1] = ccRandF( 10.0f );
        expSpd[2] = (float)( ccRand() & 1 ) * 10.0f;
        ccParticleExplode( expPos, expSpd, 5.0f, 1 );
    }
    return 1;
}
#endif

/*
================
ccBossEffThunderStorm::ccBossEffThunderStorm
================
*/
#ifdef NON_MATCHING // 0046d880 __ct__21ccBossEffThunderStormFPffi
ccBossEffThunderStorm::ccBossEffThunderStorm( float *sp, float radius, int num )
{
    float pos[4];
    float offset[4];
    float mat[4][4];
    THUNDER_T *tbl;
    int i;

    tbl = new THUNDER_T[num];
    sceVu0CopyVector( m_pos, sp );
    m_radius = radius;
    m_num = num;
    m_actCount = 0;
    m_tbl = tbl;
    for ( i = 0; i < num; i++ )
    {
        sceVu0CopyVector( pos, sp );
        ccVu0ClearVector( offset );
        offset[0] = m_radius;
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( pos, pos, offset );
        tbl->thunder = new ccBossEffThunder2( pos, 3.0f, 0 );
        tbl->interval = ( i / 3 ) * 5 + 15;
        tbl->status = 0;
        tbl++;
    }
    m_bEnabled = 1;
}
#endif

/*
================
ccBossEffThunderStorm::~ccBossEffThunderStorm
================
*/
ccBossEffThunderStorm::~ccBossEffThunderStorm()
{
    THUNDER_T *tbl;
    int n;
    int i;

    tbl = m_tbl;
    n = m_num;
    for ( i = 0; i < n; i++ )
    {
        delete tbl->thunder;
        tbl++;
    }
    delete[] m_tbl;
}

/*
================
ccBossEffThunderStorm::Draw
================
*/
#ifdef NON_MATCHING // 0046db60 Draw__21ccBossEffThunderStormFv OPEN: 64 of 137 words, control flow: retail reloads m_actCount after the post-increment compares, ours reuses the old value
void ccBossEffThunderStorm::Draw()
{
    THUNDER_T *tbl;
    int n;
    int bAll;
    int i;

    tbl = m_tbl;
    n = m_num;
    bAll = 1;
    for ( i = 0; i < n; i++ )
    {
        if ( tbl->status == 0 )
        {
            if ( tbl->interval-- == 0 )
            {
                tbl->status = 1;
                ccSeOn( 68 );
                if ( i & 1 )
                {
                    ccSeOnNote( 41, 67 );
                }
            }
            bAll = 0;
        }
        else if ( tbl->status == 1 )
        {
            bAll = 0;
            if ( tbl->thunder->m_bEnabled )
            {
                tbl->thunder->Draw();
                if ( ( i & 1 ) && tbl->thunder->m_bShock == 2 )
                {
                    ccSeOn( 35 );
                }
            }
            else
            {
                tbl->status = -1;
                if ( i == 0 )
                {
                    ccBossEffMagicSquareCreate( m_pos, 0 );
                    m_actProccess++;
                }
            }
        }
        tbl++;
    }
    if ( m_tbl->status == -1 )
    {
        if ( m_actCount++ == 57 || m_actCount == 48 || m_actCount == 39 || m_actCount == 23 || m_actCount == 4 )
        {
            m_actProccess++;
            ccSeOnNote( 68, 63 - abs( ccRand() & 7 ) );
        }
        else if ( bAll && m_actCount > 84 )
        {
            m_bEnabled = 0;
        }
    }
}
#endif

/*
================
ccBossEffBrightMagicSquare::ccBossEffBrightMagicSquare
================
*/
ccBossEffBrightMagicSquare::ccBossEffBrightMagicSquare( float *sp, float *dirc, float velocity, float genR, float outR, int num, int life, int type )
{
    FOTON_T *foton;
    int n;
    int i;
    char cltChar[32];
    ccEff *eff;
    ccStream *ccscPtcl;
    ccClutChunk *cltFoton;
    float pos[4];
    float mat[4][4];
    float height; // the debug info records it; nothing uses it
    ccParticleForceFieldParam *ff;

    foton = new FOTON_T[num];
    m_tblNum = num;
    m_tbl = foton;
    m_type = type - 3;
    m_velocity = velocity;
    m_genR = genR;
    m_outR = outR;
    m_actCount = 0;
    m_maxLife = life;
    sceVu0CopyVector( m_dirc, dirc );
    sceVu0CopyVector( m_cpos, sp );
    m_dirc[3] = 1.0f;
    if ( type != 3 )
    {
        sprintf( cltChar, "CLT_x000c%d", type - 3 );
    }
    else
    {
        sprintf( cltChar, "CLT_x000" );
    }
    ccscPtcl = ccStream::GetCCSAdrs( "particle" );
    cltFoton = (ccClutChunk *)ccscPtcl->GetChunkAdrsF( cltChar, 0 );
    for ( i = 0; i < num; i++ )
    {
        eff = new ccEff( ccscPtcl, "EFF_x000", 1 );
        eff->tex.clutChunk = cltFoton;
        foton->foton = eff;
        ccVu0ClearVector( pos );
        sceVu0UnitMatrix( mat );
        pos[0] = genR;
        ccVu0ClearVector( foton->dirc );
        if ( i & 1 )
        {
            sceVu0RotMatrixZ( mat, mat, PI );
            foton->dirc[2] = PI;
        }
        else
        {
            sceVu0RotMatrixZ( mat, mat, 0.0f );
            foton->dirc[2] = 0.0f;
        }
        sceVu0ApplyMatrix( pos, mat, pos );
        sceVu0AddVector( foton->pos, sp, pos );
        n = i / 2;
        foton->interval = n * 10;
        foton->enabled = 0;
        sceVu0CopyVector( foton->cpos, sp );
        ff = g_energyOutForceField;
        if ( 1.0f == dirc[3] )
        {
            foton->gp = new ccParticleGenerator( g_energyOutGenerator, ++ff, ++ff, 0, 0 );
        }
        else if ( 0.0f == dirc[3] )
        {
            foton->gp = new ccParticleGenerator( g_energyOutGenerator, ++ff, 0, 0, 0 );
        }
        else
        {
            foton->gp = new ccParticleGenerator( g_energyOutGenerator, ff++, ff, 0, 0 );
        }
        foton->gp->SyncPos( foton->pos );
        foton->bf = 0;
        foton->transparency = 0.0f;
        foton->radius = genR;
        foton->life = life;
        foton++;
    }
    m_bEnabled = 1;
}

/*
================
ccBossEffBrightMagicSquare::~ccBossEffBrightMagicSquare
================
*/
ccBossEffBrightMagicSquare::~ccBossEffBrightMagicSquare()
{
    int i;
    int m;
    FOTON_T *foton;

    m = m_tblNum;
    foton = m_tbl;
    for ( i = 0; i < m; i++ )
    {
        delete foton->foton;
        foton++;
    }
    foton = m_tbl;
    if ( m > 1 )
    {
        delete[] foton;
    }
    else
    {
        delete foton;
    }
}

/*
================
ccBossEffBrightMagicSquare::Draw
================
*/
void ccBossEffBrightMagicSquare::Draw()
{
    int m;
    FOTON_T *foton;
    ccEff *eff;
    float offset[4];
    float dirc;
    float genR;
    float outR;
    int maxLife;
    float radius;
    float velocity;
    int allEnd;
    float subR;
    int life;

    allEnd = 1;
    foton = m_tbl;
    m = m_tblNum;
    maxLife = m_maxLife;
    genR = m_genR;
    outR = m_outR;
    velocity = m_velocity;
    while ( m-- )
    {
        switch ( foton->enabled )
        {
        case 0:
            if ( foton->interval-- < 1 )
            {
                foton->enabled = 1;
                startParticleGenerator( foton->gp );
            }
            allEnd = 0;
            break;
        case 1:
            allEnd = 0;
            foton->cpos[2] -= velocity;
            dirc = foton->dirc[2];
            ccVu0ClearVector( offset );
            offset[0] = foton->radius * cosf( dirc );
            offset[1] = foton->radius * sinf( dirc );
            sceVu0AddVector( foton->pos, foton->cpos, offset );
            dirc += PI / 16.0f;
            if ( dirc < -PI )
            {
                dirc += PI * 2.0f;
            }
            if ( dirc > PI )
            {
                dirc -= PI * 2.0f;
            }
            foton->dirc[2] = dirc;
            subR = outR - genR;
            radius = foton->radius + subR / maxLife;
            if ( subR >= 0.0f )
            {
                if ( radius > outR )
                {
                    radius = outR;
                }
            }
            else if ( radius < outR )
            {
                radius = outR;
            }
            foton->radius = radius;
            life = foton->life;
            if ( life-- < 1 )
            {
                if ( ccCheckParticleGenerator( foton->gp ) )
                {
                    foton->gp->ParticleKill();
                }
                foton->gp = 0;
                life = 0;
                foton->enabled = -1;
            }
            foton->life = life;
            eff = foton->foton;
            eff->scaleX = eff->scaleY = 10.0f;
            eff->Draw( foton->pos, 0 );
            break;
        }
        foton++;
    }
    if ( allEnd )
    {
        m_bEnabled = 0;
    }
}

/*
================
ccBossEffRockTower::ccBossEffRockTower
================
*/
ccBossEffRockTower::ccBossEffRockTower( float *pos, int num )
{
    int i;
    char cmpName[16];
    char typeName[5] = "abcd";
    ccStream *ccscPtcl;
    TOWER_T *tbl;
    float mat[4][4];
    float offset[4];
    ccClumpChunk *cmpChunk;

    ccscPtcl = ccStream::GetCCSAdrs( "particle" );
    sprintf( cmpName, "CMP_x101%c", typeName[1] );
    cmpChunk = (ccClumpChunk *)ccscPtcl->GetChunkAdrsF( cmpName, 0 );
    tbl = new TOWER_T[num];
    m_towerTbl = tbl;
    for ( i = 0; i < num; i++ )
    {
        tbl->tower.Init( cmpChunk );
        ccVu0ClearVector( offset );
        offset[0] = ccRandF( 400.0f );
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
        sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( tbl->pos, pos, offset );
        tbl->pos[2] = -1000.0f;
        ccVu0ClearVector( tbl->scale );
        tbl->scale[0] = tbl->scale[1] = tbl->scale[2] = ccRandF( 0.5f ) + 1.0f;
        ccVu0ClearVector( tbl->dirc );
        tbl->dirc[2] = ccRandF( PI );
        tbl->interval = ( i * 5 >> 2 ) + 15;
        tbl->transparency = 1.0f;
        tbl->status = 0;
        tbl++;
    }
    m_tblNum = num;
    m_actCount = 0;
    m_actProccess = 0;
    sceVu0CopyVector( m_camView, pos );
    ccVu0ClearVector( m_camShakeWidth );
    m_camShakeWidth[0] = ccRandF( 100.0f ) + 50.0f;
    m_camShakeWidth[2] = ccRandF( 100.0f ) + 50.0f;
    m_bEnabled = 1;
}

/*
================
ccBossEffRockTower::~ccBossEffRockTower
================
*/
ccBossEffRockTower::~ccBossEffRockTower()
{
    delete[] m_towerTbl;
}

/*
================
ccBossEffRockTower::Draw
================
*/
#ifdef NON_MATCHING // 0046ea20 Draw__18ccBossEffRockTowerFv OPEN: 70 of 170 words, size: retail has one extra "andi v1,s1,1" and a nop after the effRadiateSomething2 call in case 1 (everything after it shifts by two words)
void ccBossEffRockTower::Draw()
{
    TOWER_T *tbl;
    ccClump *cmp;
    int tblNum;
    int bAllEnd;
    int cnt;
    int reserveSE1;
    float spd[4];
    float r[4];
    float v;
    float t;

    tbl = m_towerTbl;
    tblNum = m_tblNum;
    bAllEnd = 1;
    m_actCount++;
    while ( tblNum-- )
    {
        cmp = &tbl->tower;
        cmp->SetMatrix_PosRotZYXScale( tbl->pos, tbl->dirc, tbl->scale );
        cmp->SetTransparency( tbl->transparency );
        cmp->Draw();
        switch ( tbl->status )
        {
        case 0:
            if ( tbl->interval-- == 0 )
            {
                tbl->status++;
            }
            bAllEnd = 0;
            break;
        case 1:
            tbl->pos[2] += 100.0f / 3.0f;
            if ( tbl->pos[2] > -100.0f )
            {
                tbl->pos[2] = -100.0f;
                tbl->status++;
                ccVu0ClearVector( spd );
                effSmoke( tbl->pos, spd, 10.0f, 60, 114, 0x200, 0x20 );
                v = 45.0f;
                ccVu0ClearVector( r );
                r[0] = DEG2RAD( -0x4000 );
                r[2] = ccRandF( PI );
                effRadiateSomething2( tbl->pos, r, v, 4, 4 );
            }
            bAllEnd = 0;
            break;
        case 2:
            t = tbl->transparency - 1.0f / 15.0f;
            if ( t < 0.0f )
            {
                t = 0.0f;
                tbl->status++;
            }
            tbl->transparency = t;
            bAllEnd = 0;
            break;
        }
        tbl++;
    }
    cnt = m_actProccess++;
    if ( cnt > 29 && m_actProccess % 12 == 0 )
    {
        reserveSE1 = abs( ccRand() );
        ccSeOnNote( 56, ( reserveSE1 & 7 ) + 60 );
    }
    if ( bAllEnd )
    {
        m_bEnabled = 0;
    }
}
#endif

/*
================
ccBossEffAutoSamonRing::~ccBossEffAutoSamonRing
================
*/
ccBossEffAutoSamonRing::~ccBossEffAutoSamonRing()
{
    if ( m_ring )
    {
        delete m_ring;
    }
}

/*
================
ccBossEffAutoSamonRing::Draw
================
*/
#ifdef NON_MATCHING // 0046ed70 Draw__22ccBossEffAutoSamonRingFv
void ccBossEffAutoSamonRing::Draw()
{
    float s[4];

    s[0] = s[1] = s[2] = m_scaleSpd;
    s[3] = 1.0f;
    m_ring->BurstScale( s );
    m_ring->Draw();
    if ( m_ring->m_bEnabled == 0 )
    {
        m_bEnabled = 0;
        delete m_ring;
        m_ring = 0;
    }
}
#endif

/*
================
ccBossEffTransform::ccBossEffTransform
================
*/
#ifdef NON_MATCHING // 0046ee10 __ct__18ccBossEffTransformFPf OPEN: 23 of 118 words, register/schedule: retail tests the new ccClump result before copying it to a register (s4) and keeps the this/pos/ccsc registers in another order
ccBossEffTransform::ccBossEffTransform( float *pos )
{
    LAY_T *lay;
    ccStream *ccsc;
    ccClutChunk *clt;
    ccClutChunk *old;
    int i;

    ccsc = ccStream::GetCCSAdrs( "x81" );
    clt = (ccClutChunk *)ccsc->GetChunk( "CLT_ex8efc2c1" );
    old = (ccClutChunk *)ccsc->GetChunk( "CLT_ex8efc2" );
    m_cmpLay = new ccClump( (ccClumpChunk *)ccsc->GetChunk( "CMP_ex8efc2" ) );
    m_cmpLay->ChangeClut( clt, old );
    sceVu0CopyVector( m_pos, pos );
    m_count = 0;
    m_proccess = 0;
    lay = m_layTbl;
    for ( i = 0; i < 8; i++ )
    {
        lay->status = 0;
        lay->count = 0;
        lay->alpha = 0.0f;
        ccVu0ClearVector( lay->dirc );
        lay->dirc[1] = ccRandF( PI );
        lay->dirc[2] = ccRandF( PI );
        lay++;
    }
    m_bEnabled = 1;
}
#endif

/*
================
ccBossEffTransform::~ccBossEffTransform
================
*/
ccBossEffTransform::~ccBossEffTransform()
{
    delete m_cmpLay;
    m_cmpLay = 0;
}

/*
================
ccBossEffTransform::Draw
================
*/
void ccBossEffTransform::Draw()
{
    ccParticleGeneratorParam *gen;
    ccParticleForceFieldParam *ff;
    ccParticleGenerator *gp;
    int count;
    LAY_T *lay;
    ccClump *eff;
    int i;

    gen = g_transformGen;
    ff = g_transformFF;
    switch ( m_proccess )
    {
    case 0:
        gp = new ccParticleGenerator( gen, ff, 0, 0, 0 );
        sceVu0CopyVector( gp->pos, m_pos );
        startParticleGenerator( gp );
        m_proccess++;
        break;
    case 1:
        count = m_count++;
        if ( count >= 30 )
        {
            if ( ( count & 0xf ) == 0 )
            {
                EntryLay( 2 );
            }
            if ( count == 60 )
            {
                scFadeDef->EntryFlash3( 120, 30, 30, 0x80ffffff, 0.0f, 0.0f, 512.0f, 384.0f );
            }
            else if ( count >= 150 )
            {
                m_count = 0;
                m_proccess++;
            }
        }
        break;
    case 2:
        if ( m_gp && !ccCheckParticleGenerator( m_gp ) )
        {
            m_gp = 0;
        }
        if ( !m_gp && m_count++ >= 120 )
        {
            m_bEnabled = 0;
        }
        break;
    }
    lay = m_layTbl;
    eff = m_cmpLay;
    float s[4] = { 0.5f, 2.0f, 0.5f, 1.0f };
    for ( i = 0; i < 8; i++ )
    {
        if ( lay->status > 0 )
        {
            eff->SetMatrix_PosRotZYXScale( m_pos, lay->dirc, s );
            eff->SetTransparency( lay->alpha );
            eff->Draw();
            if ( lay->status == 1 )
            {
                lay->alpha += 1.0f / 30.0f;
                if ( lay->alpha >= 1.0f )
                {
                    lay->alpha = 1.0f;
                    lay->status = 2;
                }
            }
            else if ( lay->status == 2 )
            {
                lay->alpha -= 1.0f / 30.0f;
                if ( lay->alpha <= 0.0f )
                {
                    lay->alpha = 0.0f;
                    lay->status = 0;
                }
            }
        }
        lay++;
    }
}

/*
================
ccBossEffTransform::EntryLay
================
*/
void ccBossEffTransform::EntryLay( int n )
{
    LAY_T *lay;
    int i;

    lay = m_layTbl;
    for ( i = 0; i < 8; i++ )
    {
        if ( n <= 0 )
        {
            break;
        }
        if ( lay->status == 0 )
        {
            lay->status = 1;
            lay->alpha = 0.0f;
            n--;
        }
        lay++;
    }
}

/*
================
ccBossEffFinalPhotonFlash::~ccBossEffFinalPhotonFlash
================
*/
ccBossEffFinalPhotonFlash::~ccBossEffFinalPhotonFlash()
{
    delete m_corona;
}

/*
================
ccBossEffFinalPhotonFlash::Draw
================
*/
#ifdef NON_MATCHING // 0046f460 Draw__25ccBossEffFinalPhotonFlashFv
void ccBossEffFinalPhotonFlash::Draw()
{
    float dirc[4];
    float param[4];
    float s;
    ccEff *eff;

    switch ( m_actProccess )
    {
    case 0:
        eff = m_corona;
        if ( m_flashSE == 0 )
        {
            m_flashSE = 1;
            ccSeOnNote( 159, 70 );
        }
        eff->scaleX = eff->scaleY = m_scale;
        eff->SetRenderState( S_ZENABLE, 0 );
        eff->color = 0x80e0ffff;
        eff->Draw( m_pos, 0 );
        s = m_scale;
        s -= 100.0f;
        if ( s < 0.0f )
        {
            ccVu0ClearVector( dirc );
            param[0] = 0.0f;
            param[1] = 2.0f / 3.0f;
            param[2] = 10.0f;
            s = 0.0f;
            ccBossEffAutoSamonRingCreate( m_pos, dirc, param, 176 );
            Explode();
            m_actProccess++;
        }
        m_scale = s;
        break;
    case 1:
        if ( m_actCount++ == 60 )
        {
            m_bEnabled = 0;
        }
        break;
    }
}
#endif

/*
================
ccBossEffFinalPhotonFlash::Explode
================
*/
#ifdef NON_MATCHING // 0046f5c0 Explode__25ccBossEffFinalPhotonFlashFv
void ccBossEffFinalPhotonFlash::Explode()
{
    ccParticleGenerator *gp5;
    ccParticleGenerator *gp4;
    ccParticleGenerator *gp3;
    ccParticleGenerator *gp2;
    ccParticleGenerator *gp;
    float offset[4];

    sceVu0CopyVector( offset, m_pos );
    if ( m_expSE == 0 )
    {
        m_expSE = 1;
        ccSeOnNote( 35, 55 );
        ccSeOnNote( 40, 55 );
    }
    gp = new ccParticleGenerator( &BurstSmokeGenerator[2], &BurstSmokeForceField[2], 0, 0, 0 );
    offset[2] += 100.0f;
    sceVu0CopyVector( gp->pos, offset );
    startParticleGenerator( gp );
    gp2 = new ccParticleGenerator( &BurstSmokeGenerator[2], &BurstSmokeForceField[2], 0, 0, 0 );
    offset[2] += 70.0f;
    sceVu0CopyVector( gp2->pos, offset );
    startParticleGenerator( gp2 );
    gp3 = new ccParticleGenerator( &BurstSmokeGenerator[3], &BurstSmokeForceField[2], 0, 0, 0 );
    sceVu0CopyVector( gp3->pos, offset );
    startParticleGenerator( gp3 );
    gp4 = new ccParticleGenerator( &BurstSmokeGenerator[4], &BurstSmokeForceField[3], &BurstSmokeForceField[2], 0, 0 );
    offset[2] = 0.0f;
    sceVu0CopyVector( gp4->pos, offset );
    startParticleGenerator( gp4 );
    gp5 = new ccParticleGenerator( &BurstSmokeGenerator[7], &BurstSmokeForceField[6], &BurstSmokeForceField[7], &BurstSmokeForceField[8], 0 );
    offset[2] += 90.0f;
    sceVu0CopyVector( gp5->pos, offset );
    startParticleGenerator( gp5 );
    ccEnemyEffDust( m_pos, 10, 5.0f );
}
#endif

/*
================
ccBossEffSpikeRain::ccBossEffSpikeRain
================
*/
ccBossEffSpikeRain::ccBossEffSpikeRain( ccChar *ch, ccChar *master, void (*funcCB)(ccChar *, float *, int) )
{
    float mat[4][4];
    float tpos[4];
    float pos[4];
    float base[4];
    float offset[4];
    float tposP[4];
    float posP[4];
    float rad;
    float height;
    float rotZ;
    float rotY;
    int i;
    SPIKE_T *tbl;
    ccStream *ccscEff;
    ccClumpChunk *spikeChunk;

    tbl = m_spikeTbl;
    ccscEff = ccStream::GetCCSAdrs( "xeffect" );
    spikeChunk = (ccClumpChunk *)ccscEff->GetChunk( "CMP_ex71body2" );
    sceVu0CopyVector( tpos, ch->pos );
    height = ch->base->height;
    sceVu0CopyVector( base, tpos );
    base[2] += 500.0f + height;
    tpos[2] += height / 2.0f;
    sceVu0CopyVector( m_tpos, tpos );
    ccTransPosW2P( m_tposP, tpos );
    m_dmg = 0;
    m_targetChar = ch;
    m_master = master;
    m_fallSEOne = 1;
    m_funcCB = funcCB;
    for ( i = 0; i < 32; i++ )
    {
        tbl->spike.Init( spikeChunk );
        tbl->transparency = 1.0f;
        tbl->status = 0;
        tbl->interval = i * 60 / 32;
        tbl->rot = 0.0f;
        ccVu0ClearVector( offset );
        offset[0] = 200.0f;
        sceVu0UnitMatrix( mat );
        rad = ccRandF( PI );
        if ( rad < 0.0f )
        {
            rad += PI;
        }
        sceVu0RotMatrixY( mat, mat, rad );
        sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( tbl->pos, base, offset );
        sceVu0CopyVector( pos, tbl->pos );
        ccTransPosW2P( posP, pos );
        ccTransPosW2P( tposP, tpos );
        rotY = atan2( posP[2] - tposP[2], ccGetDist( tposP, posP ) );
        rotZ = ccGetDirc( posP, tposP );
        ccVu0ClearVector( offset );
        offset[0] = 50.0f;
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixY( mat, mat, rotY );
        sceVu0RotMatrixZ( mat, mat, rotZ );
        sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
        sceVu0ApplyMatrix( tbl->velocity, mat, offset );
        tbl++;
    }
    m_bEnabled = 1;
}

/*
================
ccBossEffSpikeRain::Draw
================
*/
void ccBossEffSpikeRain::Draw()
{
    SPIKE_T *tbl;
    int i;
    float mat[4][4];
    float tposP[4];
    float posP[4];
    float tpos[4];
    float rotX;
    float rotZ;
    int bAllEnd;
    float offset[4];
    float t;

    bAllEnd = 1;
    sceVu0CopyVector( tpos, m_tpos );
    ccTransPosW2P( tposP, tpos );
    if ( !ccCheckTarget( m_targetChar ) || m_targetChar->condition.dead != 0 )
    {
        tbl = m_spikeTbl;
        for ( i = 32; i--; tbl++ )
        {
            if ( tbl->status != 3 )
            {
                tbl->status = 2;
            }
        }
    }
    i = 32;
    tbl = m_spikeTbl;
    while ( i-- )
    {
        if ( tbl->status == 3 )
        {
            tbl++;
            continue;
        }
        bAllEnd = 0;
        ccTransPosW2P( posP, tbl->pos );
        sceVu0UnitMatrix( mat );
        mat[0][0] = mat[1][1] = mat[2][2] = 0.25f;
        rotX = atan2( posP[2] - tposP[2], ccGetDist( posP, tposP ) );
        rotZ = ccGetDirc( posP, tposP );
        sceVu0RotMatrixX( mat, mat, -PI / 2 );
        sceVu0RotMatrixX( mat, mat, rotX );
        sceVu0RotMatrixZ( mat, mat, rotZ );
        sceVu0TransMatrix( mat, mat, tbl->pos );
        tbl->spike.SetTransparency( tbl->transparency );
        ccSetCoordMatrix( &tbl->spike, mat );
        tbl->spike.Draw();
        if ( tbl->status == 0 )
        {
            if ( tbl->interval-- < 0 )
            {
                tbl->interval = 0;
                tbl->status = 1;
                if ( i == 31 )
                {
                    ccSeOn3DNote( 0x39, tbl->pos, 0x39 );
                }
            }
        }
        else if ( tbl->status == 1 )
        {
            ccTransPosW2P( posP, tbl->pos );
            if ( ccGetDist3D( posP, tposP ) > 50.0f )
            {
                ccVu0ClearVector( offset );
                offset[0] = 50.0f;
                sceVu0UnitMatrix( mat );
                sceVu0RotMatrixY( mat, mat, rotX );
                sceVu0RotMatrixZ( mat, mat, rotZ );
                sceVu0RotMatrixZ( mat, mat, -PI / 2 );
                sceVu0ApplyMatrix( offset, mat, offset );
                sceVu0AddVector( posP, posP, offset );
                ccTransPosP2W( tbl->pos, posP );
            }
            else
            {
                tbl->status = 2;
                if ( m_funcCB )
                {
                    m_funcCB( m_targetChar, tbl->pos, i );
                }
            }
        }
        else if ( tbl->status == 2 )
        {
            t = tbl->transparency - 0.066666667f;
            if ( t < 0.0f )
            {
                t = 0.0f;
                tbl->status = 3;
            }
            tbl->transparency = t;
        }
        tbl++;
    }
    if ( bAllEnd )
    {
        m_bEnabled = 0;
    }
}

/*
================
ccBossEffLaserShot::ccBossEffLaserShot
================
*/
#ifdef NON_MATCHING // 00470130 __ct__18ccBossEffLaserShotFPfPff
ccBossEffLaserShot::ccBossEffLaserShot( float *sp, float *ep, float v )
{
    float rotY;
    float rotZ;
    float offset[4];
    float mat[4][4];
    float spP[4];
    float epP[4];
    ccStream *ccsc;

    ccsc = ccStream::GetCCSAdrs( "xeffect" );
    m_laser = new ccClump( (ccClumpChunk *)ccsc->GetChunk( "CMP_ex31les0" ) );
    sceVu0CopyVector( m_pos, sp );
    sceVu0CopyVector( m_sp, sp );
    sceVu0CopyVector( m_ep, ep );
    ccTransPosW2P( spP, sp );
    ccTransPosW2P( epP, ep );
    rotY = atan2f( spP[2] - epP[2], ccGetDist( spP, epP ) );
    rotZ = ccGetDirc( spP, epP );
    ccVu0ClearVector( offset );
    offset[0] = v;
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixY( mat, mat, rotY );
    sceVu0RotMatrixZ( mat, mat, rotZ );
    sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
    sceVu0ApplyMatrix( m_velocity, mat, offset );
    m_bEnabled = 1;
}
#endif

/*
================
ccBossEffLaserShot::~ccBossEffLaserShot
================
*/
ccBossEffLaserShot::~ccBossEffLaserShot()
{
    delete m_laser;
}

/*
================
ccBossEffLaserShot::Draw
================
*/
#ifdef NON_MATCHING // 004703f0 Draw__18ccBossEffLaserShotFv
void ccBossEffLaserShot::Draw()
{
    float rotX;
    float rotZ;
    float mat[4][4];
    float spP[4];
    float epP[4];
    float sp[4];
    float ep[4];
    float spd[4];
    float rot[4];
    float v;

    ccTransPosW2P( spP, m_sp );
    ccTransPosW2P( epP, m_ep );
    rotX = atan2f( spP[2] - epP[2], ccGetDist( spP, epP ) );
    rotZ = ccGetDirc( spP, epP );
    sceVu0UnitMatrix( mat );
    mat[0][0] = mat[1][1] = mat[2][2] = 0.1f;
    sceVu0RotMatrixX( mat, mat, -PI / 2.0f );
    sceVu0RotMatrixX( mat, mat, rotX );
    sceVu0RotMatrixZ( mat, mat, rotZ );
    sceVu0TransMatrix( mat, mat, m_pos );
    ccSetCoordMatrix( m_laser, mat );
    m_laser->Draw();
    sceVu0CopyVector( sp, m_sp );
    sceVu0CopyVector( ep, m_pos );
    if ( ccHitCheckLM( sp, ep, 0x20000000 ) != -1.0f )
    {
        v = 45.0f;
        ccVu0ClearVector( rot );
        ccVu0ClearVector( spd );
        spd[2] = 5.0f;
        ccParticleExplode( ep, spd, 5.0f, 1 );
        spd[2] = 2.0f;
        ccParticleExplode( ep, spd, 5.0f, 1 );
        rot[0] = DEG2RAD( -0x4000 );
        rot[2] = ccRandF( PI );
        effSmokeRock( ep, rot, v, 2, 2, -1 );
        m_bEnabled = 0;
    }
    ccTransPosW2P( m_pos, m_pos );
    sceVu0AddVector( m_pos, m_pos, m_velocity );
    ccTransPosP2W( m_pos, m_pos );
}
#endif

/*
================
ccBossEffLightBallShock::~ccBossEffLightBallShock
================
*/
ccBossEffLightBallShock::~ccBossEffLightBallShock()
{
    delete m_dome;
}

/*
================
ccBossEffLightBallShock::Draw
================
*/
void ccBossEffLightBallShock::Draw()
{
    float s[4];
    float d[4];
    float r[4];
    float pos[4];
    float offset[4];
    float spd[4];
    float mat[4][4];
    float t;
    float scale;
    float v;
    int i;

    ccVu0ClearVector( s );
    ccVu0ClearVector( d );
    s[0] = s[1] = s[2] = m_scale;
    m_dome->SetMatrix_PosRotZYXScale( m_pos, d, s );
    m_dome->SetTransparency( m_transparency );
    m_dome->Draw();
    m_scale += 10.0f / 3.0f;
    t = m_transparency - 1.0f / 30.0f;
    if ( t < 0.0f )
    {
        m_bEnabled = 0;
    }
    m_transparency = t;
    if ( m_actCount-- < 1 )
    {
        m_actCount = ccRand() & 0xf;
        for ( i = 0; i < 8; i++ )
        {
            sceVu0CopyVector( pos, m_pos );
            ccVu0ClearVector( offset );
            ccVu0ClearVector( spd );
            offset[0] = fabs( ccRandF( 1000.0f ) );
            sceVu0UnitMatrix( mat );
            sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
            sceVu0ApplyMatrix( offset, mat, offset );
            sceVu0AddVector( pos, pos, offset );
            ccVu0ClearVector( r );
            v = fabs( ccRandF( 45.0f ) ) + 15.0;
            r[0] = DEG2RAD( -16384 );
            scale = fabs( ccRandF( 20.0f ) ) + 1.0;
            ccParticleExplode( pos, spd, scale, i & 1 );
            effSmoke( pos, spd, scale, 30, 31, 0x200, 0x20 );
            effSmokeRock( pos, r, v, 0, 1, -1 );
        }
    }
}

/*
================
ccBossEffStarDustFlash::ccBossEffStarDustFlash
================
*/
ccBossEffStarDustFlash::ccBossEffStarDustFlash( float *p, float *tp )
{
    ccStream *ccsc;
    ccClutChunk *clut;
    ccEffChunk *chunk;
    ccEff *eff;
    STAR_T *tbl;
    int i;
    int n;
    float offset[4];
    float mat[4][4];
    float pos[4];

    ccsc = ccStream::GetCCSAdrs( "particle" );
    chunk = (ccEffChunk *)ccsc->GetChunk( "EFF_x000" );
    clut = (ccClutChunk *)ccsc->GetChunk( "CLT_x000c7" );
    n = 64;
    tbl = new STAR_T[n];
    m_tblNum = n;
    m_starTbl = tbl;
    m_actCount = 0;
    m_actProccess = 0;
    sceVu0CopyVector( pos, p );
    pos[2] += 200.0f;
    sceVu0CopyVector( m_pos, pos );
    sceVu0CopyVector( m_cp, pos );
    eff = &m_star;
    eff->Init( chunk, 1 );
    eff->tex.clutChunk = clut;
    eff->scaleY = 10.0f;
    eff->scaleX = 10.0f;
    eff->color = 0x80e0ffff;
    eff->SetBlendType( 1 );
    for ( i = 0; i < n; i++ )
    {
        ccVu0ClearVector( offset );
        offset[0] = ccRandF( 100.0f ) + 400.0f;
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixY( mat, mat, ccRandF( PI ) );
        sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
        sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( tbl->p, pos, offset );
        sceVu0CopyVector( tbl->bp, tbl->p );
        tbl->interval = i / 5 * 5;
        tbl->status = 0;
        tbl->transparency = 1.0f;
        tbl->scale = 40.0f;
        tbl->velocity = 0.0f;
        tbl++;
    }
    eff = &m_energy;
    eff->Init( (ccEffChunk *)ccsc->GetChunk( "EFF_x000" ), 1 );
    eff->tex.clutChunk = clut;
    eff->color = 0x80e0ffff;
    eff->scaleY = 0.0f;
    eff->scaleX = 0.0f;
    m_eScale = 0.0f;
    m_transparency = 1.0f;
    m_energyUp = 0;
    m_oldCamID = camID;
    sceVu0CopyVector( m_targetPos, tp );
    tp[2] += 3000.0f;
    sceVu0CopyVector( m_camPos, tp );
    m_camV = -5.0f;
    m_camA = -4.9f;
    m_camRot = 0.0f;
    m_effRain = 0;
    m_bEnabled = 1;
}

/*
================
ccBossEffStarDustFlash::~ccBossEffStarDustFlash
================
*/
ccBossEffStarDustFlash::~ccBossEffStarDustFlash()
{
    delete m_starTbl;
    delete m_effRain;
}

/*
================
ccBossEffStarDustFlash::Draw
================
*/
void ccBossEffStarDustFlash::Draw()
{
    switch ( m_actProccess )
    {
    case 0:
        _Generate();
        break;
    case 1:
        _Birst();
        break;
    case 2:
        _CameraDown();
        break;
    case 3:
        _Fall();
        break;
    default:
        m_bEnabled = 0;
        break;
    }
}

/*
================
ccBossEffStarDustFlash::_Generate
================
*/
void ccBossEffStarDustFlash::_Generate()
{
    float p0[4];
    float p1[4];
    float v;
    float s;
    char allEnd;
    char allGen;
    int i;
    STAR_T *tbl;
    ccEff *eff;
    int n;
    char allUp;

    allUp = allEnd = 1;
    allGen = 1;
    n = m_tblNum;
    tbl = m_starTbl;
    eff = &m_star;
    if ( cmn_bossCam->ResetFlg == 5 )
    {
        sceVu0CopyVector( cmn_bossCam->CamView, m_cp );
    }
    if ( m_energyUp >= m_tblNum / 3 && m_actCount++ < 60 )
    {
        m_cp[2] += ( 3000.0f - m_cp[2] ) / 60.0f;
    }
    for ( i = 0; i < n; i++ )
    {
        switch ( tbl->status )
        {
        case 0:
            if ( tbl->interval-- < 0 )
            {
                tbl->status++;
                tbl->interval = 0;
            }
            break;
        case 1:
            s = tbl->scale;
            s -= 8.0f;
            if ( s < 10.0f )
            {
                s = 10.0f;
                m_energyUp++;
                tbl->status = 3;
                tbl->interval = 60;
                tbl->velocity = -45.0f;
            }
            tbl->scale = s;
            break;
        case 3:
            tbl->p[2] += ( 3000.0f - ( tbl->p[2] - tbl->bp[2] ) ) / 60.0f;
            if ( tbl->interval-- < 0 )
            {
                tbl->interval = ( i >> 2 ) * 5;
                tbl->status++;
                ccTransPosW2P( p0, tbl->p );
                ccTransPosW2P( p1, m_cp );
                tbl->dist3D = ccGetDist3D( p0, p1 );
            }
            break;
        case 5:
            if ( tbl->interval-- < 0 )
            {
                tbl->interval = 45;
                tbl->status++;
                ccBossEffThunder3Create( &tbl->p, &m_cp, 1.0f, 15, 1, 1 );
            }
            break;
        case 6:
            if ( tbl->interval-- < 0 )
            {
                _Concentrate( tbl );
            }
            break;
        case 2:
        case 4:
            break;
        }
        if ( tbl->status != 7 )
        {
            allEnd = 0;
        }
        if ( tbl->status != 2 )
        {
            allGen = 0;
        }
        if ( tbl->status != 4 )
        {
            allUp = 0;
        }
        if ( tbl->status > 0 )
        {
            eff->transparency = tbl->transparency;
            eff->scaleX = eff->scaleY = tbl->scale;
            eff->Draw( tbl->p, 0 );
        }
        tbl++;
    }
    v = m_eScale;
    if ( v )
    {
        ccEff *eff = &m_energy;

        eff->scaleX = eff->scaleY = v;
        eff->Draw( m_cp, 0 );
    }
    if ( allUp )
    {
        tbl = m_starTbl;
        for ( i = 0; i < m_tblNum; i++ )
        {
            tbl->interval = ( i >> 2 ) * 5;
            tbl->status = 5;
            tbl++;
        }
    }
    if ( allEnd )
    {
        m_actProccess++;
        m_actCount = 0;
    }
}

/*
================
ccBossEffStarDustFlash::_Concentrate
================
*/
void ccBossEffStarDustFlash::_Concentrate( ccBossEffStarDustFlash::STAR_T *star )
{
    int type;
    float offset[4];
    float mat[4][4];
    float posP[4];
    float tposP[4];
    float d[4];
    float param[4];
    float t;
    float dist;
    float dirc;
    float dist3D;
    float tan;

    ccTransPosW2P( posP, star->p );
    ccTransPosW2P( tposP, m_cp );
    dirc = ccGetDirc( posP, tposP );
    dist = ccGetDist( posP, tposP );
    dist3D = ccGetDist3D( posP, tposP );
    tan = atan2f( posP[2] - tposP[2], dist );
    if ( tan < -PI )
    {
        tan += PI * 2.0f;
    }
    if ( tan > PI )
    {
        tan -= PI * 2.0f;
    }
    if ( dist3D > 25.0f )
    {
        ccVu0ClearVector( offset );
        offset[0] = 25.0f;
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixY( mat, mat, tan );
        sceVu0RotMatrixZ( mat, mat, dirc );
        sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( posP, posP, offset );
        ccTransPosP2W( star->p, posP );
        if ( star->dist3D <= 0.0f )
        {
            t = 0.0f;
        }
        else
        {
            t = dist3D / star->dist3D;
        }
        if ( t < 0.0f )
        {
            t = 0.0f;
        }
        star->transparency = t;
    }
    else
    {
        star->status++;
        ccVu0ClearVector( param );
        ccVu0ClearVector( d );
        d[0] = ccRandF( PI );
        d[2] = ccRandF( PI );
        type = ccRand() & 7;
        param[0] = 0.5f;
        param[1] = 1.0f;
        param[3] = 40.0f;
        ccBossEffAutoSamonRingCreate( star->p, d, param, type + 190 );
        star->transparency = 0.0f;
        m_eScale += 200.0f / (float)m_tblNum;
    }
}

/*
================
ccBossEffStarDustFlash::_Birst
================
*/
#ifdef NON_MATCHING // 00471600 _Birst__22ccBossEffStarDustFlashFv
void ccBossEffStarDustFlash::_Birst()
{
    if ( m_actCount++ == 15 )
    {
        ccEntryScreenFlash( 15, 0x80e0ffff, SCREEN_WIDTH, SCREEN_HEIGHT );
        m_actProccess++;
    }
    m_energy.scaleX = m_energy.scaleY = m_eScale;
    m_energy.Draw( m_cp, 0 );
}
#endif

/*
================
ccBossEffStarDustFlash::_CameraDown
================
*/
#ifdef NON_MATCHING // 004716a0 _CameraDown__22ccBossEffStarDustFlashFv
void ccBossEffStarDustFlash::_CameraDown()
{
    float rot;
    float centerPos[4];
    float centerPosP[4];
    float tposP[4];
    float centerDirc;
    float mat[4][4];
    float offset[4];
    float vp[4];
    float cp[4];
    float camRot[4];
    float h;

    h = m_camPos[2] + m_camV;
    if ( h < 200.0f )
    {
        m_actProccess++;
        m_effRain = new ccBossEffLaserRain( m_targetPos );
        ccVu0ClearVector( centerPos );
        ccTransPosW2P( centerPosP, centerPos );
        ccTransPosW2P( tposP, m_targetPos );
        centerDirc = ccGetDirc( tposP, centerPosP );
        ccVu0ClearVector( offset );
        offset[0] = 2000.0f;
        offset[2] = 110.0f;
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixZ( mat, mat, centerDirc );
        sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( vp, tposP, offset );
        ccTransPosP2W( vp, vp );
        sceVu0CopyVector( cp, m_targetPos );
        cp[2] += 300.0f;
        cmn_bossCam->SetFreeCamPosView( vp, cp );
    }
    else
    {
        m_camPos[2] = h;
        m_camV += m_camA;
        cmn_bossCam->SetFreeCamPosView( m_camPos, m_targetPos );
        rot = m_camRot;
        ccVu0ClearVector( camRot );
        camRot[0] = rot;
        cameraSetRot( camRot, 3 );
        rot += PI / 2.0f;
        if ( rot > PI )
        {
            rot -= PI * 2.0f;
        }
        m_camRot = rot;
    }
}
#endif

/*
================
ccBossEffStarDustFlash::_Fall
================
*/
void ccBossEffStarDustFlash::_Fall()
{
    float v[4];

    m_effRain->Draw();
    if ( m_effRain->m_bEnabled == 0 )
    {
        m_actProccess++;
    }
    v[0] = v[1] = v[2] = 50.0f;
    v[3] = 1.0f;
    cmn_bossCam->QuakeCam( v );
}

/*
================
ccBossEffThunder3::ccBossEffThunder3
================
*/
#ifdef NON_MATCHING // 00471940 __ct__17ccBossEffThunder3FPA4_fPA4_ffiii
ccBossEffThunder3::ccBossEffThunder3( float (*sp)[4], float (*ep)[4], float scale, int life, int sync, int type )
{
    ccStream *ccsc = ccStream::GetCCSAdrs( "particle" );
    char *cltstr[2] = { "CLT_x012", "CLT_x012c1" };
    if ( type < 0 )
    {
        type = 0;
    }
    else if ( type > 1 )
    {
        type = 1;
    }
    ccClumpChunk *cmp = (ccClumpChunk *)ccsc->GetChunk( "CMP_x012" );
    ccClutChunk *clt = (ccClutChunk *)ccsc->GetChunk( cltstr[type] );
    m_spSync = 0;
    m_epSync = 0;
    sceVu0CopyVector( m_sp, *sp );
    sceVu0CopyVector( m_ep, *ep );
    switch ( sync )
    {
    case 1:
        m_spSync = sp;
        break;
    case 2:
        m_epSync = ep;
        break;
    case 3:
        m_spSync = sp;
        m_epSync = ep;
        break;
    }
    m_thunder.Init( cmp );
    m_thunder.ChangeClut( clt, (ccClutChunk *)0 );
    m_transparency = 1.0f;
    m_anmIndex = 0;
    m_actProccess = 0;
    m_life = life;
    m_tblNum = 8;
    m_scale = scale;
    m_coTbl = new CONNECTION_T[m_tblNum];
    m_bEnabled = 1;
}
#endif

/*
================
ccBossEffThunder3::~ccBossEffThunder3
================
*/
ccBossEffThunder3::~ccBossEffThunder3()
{
    delete[] m_coTbl;
}

/*
================
ccBossEffThunder3::Draw
================
*/
void ccBossEffThunder3::Draw()
{
    int i;
    int m;
    CONNECTION_T *co;
    float offset[4];
    float o[4];
    float rotz;
    float mat[4][4];
    float sp[4];
    float ep[4];
    float posP[4];
    float tposP[4];
    CONNECTION_T *nco;
    float tan;
    float dircZ;
    float dist;
    float dist3D;
    float scale;
    float transparency;
    ccClump *bow;
    float t;

    co = m_coTbl;
    transparency = m_transparency;
    bow = &m_thunder;
    sceVu0CopyVector( sp, m_sp );
    sceVu0CopyVector( ep, m_ep );
    if ( m_spSync )
    {
        sceVu0CopyVector( sp, *m_spSync );
    }
    if ( m_epSync )
    {
        sceVu0CopyVector( ep, *m_epSync );
    }
    m = m_tblNum;
    ccTransPosW2P( posP, sp );
    ccTransPosW2P( tposP, ep );
    dist3D = ccGetDist3D( posP, tposP );
    dist3D /= (float)m;
    dircZ = ccGetDirc( posP, tposP );
    tan = atan2f( posP[2] - tposP[2], ccGetDist( posP, tposP ) );
    for ( i = 0; i < m; i++ )
    {
        ccVu0ClearVector( offset );
        offset[0] = (float)i * dist3D;
        ccVu0ClearVector( o );
        o[1] = ccRandF( 200.0f );
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixX( mat, mat, ccRandF( PI ) );
        sceVu0ApplyMatrix( o, mat, o );
        sceVu0AddVector( offset, offset, o );
        rotz = ccRandF( PI );
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixY( mat, mat, tan );
        sceVu0RotMatrixZ( mat, mat, dircZ );
        sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( co->pos, sp, offset );
        co++;
    }
    sceVu0CopyVector( m_coTbl->pos, sp );
    sceVu0CopyVector( m_coTbl[m_tblNum - 1].pos, ep );
    co = m_coTbl;
    nco = co + 1;
    scale = m_scale;
    for ( i = 0; i < m_anmIndex - 1; i++ )
    {
        ccTransPosW2P( posP, co->pos );
        ccTransPosW2P( tposP, nco->pos );
        dircZ = ccGetDirc( posP, tposP );
        dist = ccGetDist( posP, tposP );
        dist3D = ccGetDist3D( posP, tposP );
        tan = atan2f( co->pos[2] - nco->pos[2], dist );
        if ( tan < -PI )
        {
            tan += PI * 2.0f;
        }
        if ( tan > PI )
        {
            tan -= PI * 2.0f;
        }
        sceVu0UnitMatrix( mat );
        mat[0][0] = scale;
        mat[1][1] = dist3D * 0.0011111111f;
        mat[2][2] = scale;
        sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
        sceVu0RotMatrixY( mat, mat, tan );
        sceVu0RotMatrixZ( mat, mat, dircZ );
        sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
        sceVu0TransMatrix( mat, mat, co->pos );
        ccSetCoordMatrix( bow, mat );
        bow->SetTransparency( transparency );
        bow->Draw();
        co++;
        nco++;
    }
    if ( m_anmIndex == m_tblNum )
    {
        if ( m_life > 0 )
        {
            m_life--;
        }
        else
        {
            t = m_transparency;
            t -= 0.033333335f;
            if ( t < 0.0f )
            {
                t = 0.0f;
                m_bEnabled = 0;
            }
            m_transparency = t;
        }
    }
    else
    {
        m_anmIndex++;
    }
}

/*
================
ccBossEffEnergyGrow::ccBossEffEnergyGrow
================
*/
ccBossEffEnergyGrow::ccBossEffEnergyGrow( float *pos, float *gp, float *vp, float *rp, float *fp, int life, int type )
{
    int n;
    ENERGY_T *tbl;
    ccStream *ccscPtcl;
    ccEffChunk *eff;
    ccClutChunk *clt;
    char *cltStr;

    n = (int)gp[2];
    tbl = new ENERGY_T[n];
    memset( tbl, 0, n * sizeof( ENERGY_T ) );
    m_tblNum = n;
    m_energyTbl = tbl;
    sceVu0CopyVector( m_pos, pos );
    m_genV = (int)gp[0];
    m_genA = (int)gp[1];
    m_genRnd = gp[3];
    m_movV = vp[0];
    m_movA = vp[1];
    m_movMax = vp[2];
    m_movRnd = vp[3];
    m_radius = rp[0];
    m_radV = rp[1];
    m_radMax = rp[2];
    m_radRnd = rp[3];
    m_fadeIn = fp[0];
    m_noFade = fp[1];
    m_fadeOut = fp[2];
    m_fadeRnd = fp[3];
    m_life = life;
    ccscPtcl = ccStream::GetCCSAdrs( "particle" );
    eff = (ccEffChunk *)ccscPtcl->GetChunk( "EFF_x005" );
    cltStr = 0;
    if ( type >= 134 && type <= 140 )
    {
        char *c[7] = { "CLT_x005", "CLT_x005c1", "CLT_x005c2", "CLT_x005c3", "CLT_x005c4", "CLT_x005c5", "CLT_x005c6" };

        type -= 134;
        cltStr = c[type];
    }
    if ( cltStr )
    {
        clt = (ccClutChunk *)ccscPtcl->GetChunk( cltStr );
    }
    m_energy.Init( eff, 1 );
    m_energy.tex.clutChunk = clt;
    m_energy.scaleX = m_energy.scaleY = 5.0f;
    _Entry( 1 );
    m_bEnabled = 1;
}

/*
================
ccBossEffEnergyGrow::~ccBossEffEnergyGrow
================
*/
ccBossEffEnergyGrow::~ccBossEffEnergyGrow()
{
    delete[] m_energyTbl;
}

/*
================
ccBossEffEnergyGrow::Draw
================
*/
#ifdef NON_MATCHING // 004724e0 Draw__19ccBossEffEnergyGrowFv OPEN: 34 of 185 words, register/schedule: retail keeps the fade value t in $f2 with the 1.0f constant in $f1 and loads t before the constant; ours puts the constant in $f2 and t in $f0/$f1
void ccBossEffEnergyGrow::Draw()
{
    int i;
    ENERGY_T *tbl;
    ccEff *eff;
    float t;
    int allend;
    float movA;
    float movMax;
    float movV;

    eff = &m_energy;
    allend = 1;
    movA = m_movA;
    movMax = m_movMax;
    movV = m_movV;
    tbl = m_energyTbl;
    for ( i = 0; i < m_tblNum; i++ )
    {
        if ( tbl->status )
        {
            allend = 0;
            eff->transparency = tbl->transparency;
            eff->Draw( tbl->pos, tbl->anmIndex );
            tbl->pos[2] += tbl->velocity;
            tbl->velocity += movA;
            if ( movV < movMax && tbl->velocity > movMax )
            {
                tbl->velocity = movMax;
            }
        }
        switch ( tbl->status )
        {
        case 1:
            t = tbl->transparency + 1.0f / tbl->fadeIn;
            if ( t > 1.0f )
            {
                t = 1.0f;
                tbl->status++;
            }
            tbl->transparency = t;
            break;
        case 2:
            t = tbl->noFade - 1.0f;
            if ( t < 0.0f )
            {
                t = 0.0f;
                tbl->status++;
            }
            tbl->noFade = t;
            break;
        case 3:
            t = tbl->transparency - 1.0f / tbl->fadeOut;
            if ( t < 0.0f )
            {
                t = 0.0f;
                tbl->status = 0;
            }
            tbl->transparency = t;
            break;
        }
        tbl++;
    }
    if ( m_life )
    {
        _Entry( m_genV );
    }
    if ( m_genA )
    {
        m_genV += m_genA;
    }
    if ( m_genRnd != 0.0f )
    {
        m_genV = (int)( m_genV * ccRandF( 1.0f ) );
    }
    if ( m_genV < 0 )
    {
        m_genV = -m_genV;
    }
    if ( m_radius < m_radMax )
    {
        m_radius += m_radV;
    }
    if ( m_life > 0 )
    {
        m_life--;
    }
    if ( m_life < 1 && allend )
    {
        m_bEnabled = 0;
    }
}
#endif

/*
================
ccBossEffEnergyGrow::_Entry
================
*/
void ccBossEffEnergyGrow::_Entry( int n )
{
    int i;
    int k;
    int index;
    int tblNum;
    float pos[4];
    float offset[4];
    float mat[4][4];
    float radius;
    float velocity;
    float movRnd;
    ENERGY_T *tbl;
    float radRnd;
    float rnd;
    int fadeIn;
    int fadeOut;
    int noFade;
    float fadeRnd;

    index = 0;
    tblNum = m_tblNum;
    radius = m_radius;
    velocity = m_movV;
    movRnd = m_movRnd;
    tbl = m_energyTbl;
    radRnd = m_radRnd;
    fadeIn = (int)m_fadeIn;
    fadeOut = (int)m_fadeOut;
    noFade = (int)m_noFade;
    fadeRnd = m_fadeRnd;
    sceVu0CopyVector( pos, m_pos );
    for ( i = 0; i < n; i++ )
    {
        for ( k = index; k < tblNum; k++ )
        {
            if ( tbl->status == 0 )
            {
                rnd = radRnd + fabs( ccRandF( 1.0f - radRnd ) );
                ccVu0ClearVector( offset );
                offset[0] = radius * rnd;
                sceVu0UnitMatrix( mat );
                sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
                sceVu0ApplyMatrix( offset, mat, offset );
                sceVu0AddVector( tbl->pos, pos, offset );
                rnd = 1.0f;
                if ( movRnd )
                {
                    if ( movRnd == 1.0f )
                    {
                        rnd = fabs( ccRandF( 1.0f ) );
                    }
                    else
                    {
                        rnd = movRnd + fabs( ccRandF( 1.0f - movRnd ) );
                    }
                }
                tbl->velocity = velocity * rnd;
                rnd = 1.0f;
                if ( fadeRnd )
                {
                    if ( fadeRnd == 1.0f )
                    {
                        rnd = fabs( ccRandF( 1.0f ) );
                    }
                    else
                    {
                        rnd = fadeRnd + fabs( ccRandF( 1.0f - fadeRnd ) );
                    }
                }
                tbl->fadeIn = fadeIn * rnd;
                tbl->noFade = noFade * rnd;
                tbl->fadeOut = fadeOut * rnd;
                tbl->status = 1;
                tbl->transparency = 1.0f;
                index++;
                tbl++;
                break;
            }
            index++;
            tbl++;
        }
    }
}

/*
================
ccBossEffFlush::~ccBossEffFlush
================
*/
ccBossEffFlush::~ccBossEffFlush()
{
    delete m_corona;
    m_corona = 0;
}

/*
================
ccBossEffFlush::Draw
================
*/
void ccBossEffFlush::Draw()
{
    ccEff *eff;

    eff = m_corona;
    eff->scaleX = eff->scaleY = m_scale;
    eff->SetRenderState( S_ZENABLE, 0 );
    eff->color = 0x80e0ffff;
    eff->Draw( m_pos, 0 );
    m_scale += ( m_es - m_ss ) / 10.0f;
    if ( m_scale < m_es )
    {
        m_scale = m_ss;
        m_bEnabled = 0;
    }
}

/*
================
ccBossEffRefrectionLaser::ccBossEffRefrectionLaser
================
*/
ccBossEffRefrectionLaser::ccBossEffRefrectionLaser( float *sp, float *ep, ccChar * *refChar, int tpNum, void (*func)(ccChar *) )
{
    ccStream *ccscEff;
    int i;
    float t;
    CONNECTION_T *co;

    m_refNum = tpNum + 2;
    m_refIndex = 1;
    m_spd = 200.0f;
    m_func = func;
    ccDupTable( (void **)&m_refCharTbl, refChar, tpNum * 4 );
    m_refPoints = (float ( * )[4])new float[( tpNum + 2 ) * 4];
    for ( i = 1; i < tpNum + 1; i++ )
    {
        sceVu0CopyVector( m_refPoints[i], m_refCharTbl[i - 1]->pos );
    }
    sceVu0CopyVector( m_refPoints[0], sp );
    sceVu0CopyVector( m_refPoints[tpNum + 1], ep );
    co = m_connection;
    t = 1.0f;
    for ( int i = 0; i < 16; i++ )
    {
        sceVu0CopyVector( co->pos, sp );
        co->transparency = t;
        t -= 0.0625f;
        if ( t < 0.0f )
        {
            t = 0.0f;
        }
        co->status = 0;
        co++;
    }
    ccscEff = ccStream::GetCCSAdrs( "xeffect" );
    m_laserBlue = new ccObj( (ccObjChunk *)ccscEff->GetChunk( "OBJ_ex31les1" ) );
    ccSetModelAlphaBlend( m_laserBlue->model );
    m_laserWhite = new ccObj( (ccObjChunk *)ccscEff->GetChunk( "OBJ_ex31les0" ) );
    m_anmHead = new ccAnm;
    m_anmHead->SetAnm( ccscEff, "ANM_ex31les3", 0 );
    m_anmHead->SetBlendType( 1 );
    m_cmpHead = new ccClump( (ccClumpChunk *)ccscEff->GetChunk( "CMP_ex31les3" ) );
    m_bEnabled = 1;
}

/*
================
ccBossEffRefrectionLaser::~ccBossEffRefrectionLaser
================
*/
ccBossEffRefrectionLaser::~ccBossEffRefrectionLaser()
{
    delete[] m_refCharTbl;
    delete[] m_refPoints;
    delete m_laserBlue;
    delete m_laserWhite;
    delete m_anmHead;
    delete m_cmpHead;
}

/*
================
ccBossEffRefrectionLaser::Draw
================
*/
void ccBossEffRefrectionLaser::Draw()
{
    CONNECTION_T *co;
    float spP[4];
    float npP[4];
    float mat[4][4];
    float s;
    ccObj *laserBlue;
    ccObj *laserWhite;
    float matAnm[4][4];
    float matObj[4][4];
    int i;
    int allStop;

    co = m_connection;
    laserBlue = m_laserBlue;
    laserWhite = m_laserWhite;
    if ( m_connection[0].status == 0 )
    {
        ccTransPosW2P( spP, co->pos );
        ccTransPosW2P( npP, co[1].pos );
        sceVu0UnitMatrix( mat );
        sceVu0UnitMatrix( matObj );
        sceVu0UnitMatrix( matAnm );
        sceVu0RotMatrixX( mat, mat, atan2f( spP[2] - npP[2], ccGetDist( spP, npP ) ) );
        sceVu0RotMatrixZ( mat, mat, ccGetDirc( spP, npP ) );
        sceVu0TransMatrix( mat, mat, co->pos );
        sceVu0RotMatrixX( matAnm, matAnm, PI / 2.0f );
        sceVu0MulMatrix( matAnm, mat, matAnm );
        m_anmHead->Animate();
        ccSetCoordMatrix( m_anmHead, matAnm );
        m_anmHead->Draw();
        matObj[0][0] = matObj[1][1] = 2.0f;
        matObj[2][2] = 3.0f;
        sceVu0RotMatrixX( matObj, matObj, -PI / 2.0f );
        sceVu0MulMatrix( matObj, mat, matObj );
        ccSetCoordMatrix( m_cmpHead, matObj );
        m_cmpHead->Draw();
    }
    {
        int i;

        for ( i = 0; i < 15; i++ )
        {
            if ( co[1].status == 0 )
            {
                ccTransPosW2P( spP, co->pos );
                ccTransPosW2P( npP, co[1].pos );
                s = ccGetDist3D( spP, npP ) / 2000.0f;
                sceVu0UnitMatrix( mat );
                mat[2][2] = s;
                sceVu0RotMatrixX( mat, mat, -PI / 2.0f );
                sceVu0RotMatrixX( mat, mat, atan2f( spP[2] - npP[2], ccGetDist( spP, npP ) ) );
                sceVu0RotMatrixZ( mat, mat, ccGetDirc( spP, npP ) );
                sceVu0TransMatrix( mat, mat, co->pos );
                ccSetCoordMatrix( laserWhite, mat );
                laserWhite->SetTransparency( co->transparency );
                laserWhite->Draw( 1.0f );
                ccDrawEnv::active->SetFogBlend( 50.0f, 0xff0000 );
                ccSetCoordMatrix( laserBlue, mat );
                laserBlue->SetTransparency( co->transparency );
                laserBlue->Draw( 1.0f );
                ccDrawEnv::active->ResetFogBlend();
            }
            co++;
        }
    }
    co = m_connection;
    if ( m_refIndex == m_refNum - 1 )
    {
        float spd[4];
        float offset[4];
        float pos[4];
        float mat[4][4];
        float v[4];
        int i;

        allStop = 1;
        ccTransPosW2P( npP, m_refPoints[m_refIndex] );
        for ( i = 0; i < 16; i++ )
        {
            if ( co->status == 0 )
            {
                ccTransPosW2P( spP, co->pos );
                if ( ccGetDist3D( spP, npP ) <= m_spd )
                {
                    co->status = 1;
                    if ( i == 0 )
                    {
                        ccVu0ClearVector( offset );
                        offset[0] = ccRandF( 100.0f );
                        sceVu0UnitMatrix( mat );
                        sceVu0RotMatrixY( mat, mat, ccRandF( PI ) );
                        sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
                        sceVu0ApplyMatrix( offset, mat, offset );
                        ccTransPosW2P( pos, co->pos );
                        sceVu0AddVector( pos, pos, offset );
                        ccTransPosP2W( pos, pos );
                        ccVu0ClearVector( spd );
                        effExplode3( pos, spd, 1.5f, -1 );
                        if ( cmn_bossCam )
                        {
                            v[0] = v[1] = 35.0f;
                            v[2] = 50.0f;
                            v[3] = 1.0f;
                            cmn_bossCam->QuakeCam( v );
                        }
                    }
                }
                else
                {
                    allStop = 0;
                }
            }
            co++;
        }
        if ( allStop )
        {
            OffEnabled();
        }
    }
    else if ( co->status == 0 )
    {
        ccTransPosW2P( spP, co->pos );
        ccTransPosW2P( npP, m_refPoints[m_refIndex] );
        if ( ccGetDist3D( spP, npP ) <= m_spd )
        {
            sceVu0CopyVector( co->pos, m_refPoints[m_refIndex] );
            if ( m_func )
            {
                m_func( m_refCharTbl[m_refIndex - 1] );
            }
            m_refIndex++;
        }
    }
    co = &m_connection[15];
    for ( i = 15; i > 0; i-- )
    {
        sceVu0CopyVector( co->pos, co[-1].pos );
        co--;
    }
    {
        float velocity[4];
        float (*points)[4];

        co = m_connection;
        points = m_refPoints;
        ccCalcLaserVelocity( velocity, co->pos, points[m_refIndex], m_spd );
        if ( co->status == 0 )
        {
            ccTransPosW2P( spP, co->pos );
            sceVu0AddVector( spP, spP, velocity );
            ccTransPosP2W( co->pos, spP );
        }
    }
}

/*
================
ccBossEffRefrectionLaser::OffEnabled
================
*/
void ccBossEffRefrectionLaser::OffEnabled()
{
    m_bEnabled = 0;
}

/*
================
ccBossEffWave::~ccBossEffWave
================
*/
ccBossEffWave::~ccBossEffWave()
{
    delete m_anmWave;
}

/*
================
ccBossEffWave::Draw
================
*/
#ifdef NON_MATCHING // 00473a30 Draw__13ccBossEffWaveFv
void ccBossEffWave::Draw()
{
    int anmEnd = m_anmWave->AnimateForward();

    m_anmWave->SetTransMatrix( m_pos );
    m_anmWave->Draw();
    if ( anmEnd )
    {
        m_bEnabled = 0;
    }
    m_func( m_anmWave, m_pos );
}
#endif

/*
================
ccBossEffEnergyGrow2::ccBossEffEnergyGrow2
================
*/
#ifdef NON_MATCHING // 00473af0 __ct__20ccBossEffEnergyGrow2FPf OPEN: 125 of 206 words, register/schedule: retail branches on the new ccEff result in $v0 and copies it to s4 inside the block (the join stores $v0); ours copies it to s4 before the test and stores s4, and shifts the rest by two words
ccBossEffEnergyGrow2::ccBossEffEnergyGrow2( float *pos )
{
    ccStream *ccsc;
    ccClutChunk *clutR;
    ccClutChunk *clutW;
    ccClutChunk *cltOld;
    ccParticleGenerator *gp;
    ccParticleGeneratorParam *gen;
    ccParticleForceFieldParam *ff;

    sceVu0CopyVector( m_pos, pos );
    ccVu0ClearVector( m_dirc );
    m_scale = 100.0f;
    m_transparency = 0.0f;
    m_actCount = m_actProccess = 0;
    ccsc = ccStream::GetCCSAdrs( "particle" );
    clutR = (ccClutChunk *)ccsc->GetChunkAdrsF( "CLT_x000c1", 0 );
    clutW = (ccClutChunk *)ccsc->GetChunkAdrsF( "CLT_x000c7", 0 );
    cltOld = (ccClutChunk *)ccsc->GetChunkAdrsF( "CLT_x000", 0 );
    m_effPhoton = new ccEff( (ccEffChunk *)ccsc->GetChunkAdrsF( "EFF_x000", 0 ), 1 );
    m_effPhoton->ChangeClut( clutR, cltOld );
    m_effPhoton->SetFogSw( 0 );
    m_effPhoton->SetBlendType( 1 );
    m_effPhotonW = new ccEff( (ccEffChunk *)ccsc->GetChunkAdrsF( "EFF_x000", 0 ), 1 );
    m_effPhotonW->ChangeClut( clutW, cltOld );
    m_effPhotonW->SetFogSw( 0 );
    m_effPhotonW->SetBlendType( 1 );
    gen = g_energyChargeGenerator;
    ff = g_energyChargeForceField;
    gp = new ccParticleGenerator( &gen[0], &ff[5], &ff[7], 0, 0 );
    gp->pTexMod = 108;
    sceVu0CopyVector( gp->pos, m_pos );
    startParticleGenerator( gp );
    m_shock = new ccAnm;
    m_shock->SetAnm( ccsc, "ANM_x501", 0 );
    m_shock->SetBlendType( 1 );
    m_shock->frameSpd = 256;
    m_bEnabled = 1;
}
#endif

/*
================
ccBossEffEnergyGrow2::~ccBossEffEnergyGrow2
================
*/
ccBossEffEnergyGrow2::~ccBossEffEnergyGrow2()
{
    delete m_effPhoton;
    delete m_shock;
}

/*
================
ccBossEffEnergyGrow2::Draw
================
*/
#ifdef NON_MATCHING // 00473ed0 Draw__20ccBossEffEnergyGrow2Fv
void ccBossEffEnergyGrow2::Draw()
{
    int anmEnd;
    float s[4];
    ccEff *eff;
    float t;

    t = m_transparency;
    switch ( m_actProccess )
    {
    case 0:
        t += 1.0f / 150.0f;
        if ( t > 1.0f )
        {
            t = 1.0f;
            m_actProccess++;
        }
        m_transparency = t;
        eff = m_effPhoton;
        eff->transparency = t;
        eff->scaleX = eff->scaleY = m_scale;
        eff->Draw( m_pos, 0 );
        eff = m_effPhotonW;
        eff->transparency = t;
        eff->scaleX = eff->scaleY = m_scale;
        eff->Draw( m_pos, 0 );
        break;
    case 1:
        s[0] = s[1] = s[2] = 5.0f;
        s[3] = 1.0f;
        anmEnd = m_shock->AnimateForward();
        if ( anmEnd == 0 )
        {
            m_shock->SetMatrix_PosRotZYXScale( m_pos, m_dirc, s );
            m_shock->Draw();
        }
        else
        {
            m_bEnabled = 0;
        }
        m_dirc[1] += PI / 18.0f;
        if ( m_dirc[1] > PI )
        {
            m_dirc[1] -= PI * 2.0f;
        }
        m_dirc[2] += PI / 3.0f;
        if ( m_dirc[2] > PI )
        {
            m_dirc[2] -= PI * 2.0f;
        }
        break;
    }
}
#endif

/*
================
ccBossEffDrain::Draw
================
*/
void ccBossEffDrain::Draw()
{
    ccParticleGeneratorParam *gen;
    ccParticleForceFieldParam *ff;

    gen = g_rootDrainGen;
    ff = g_rootDrainFF;
    switch ( m_proccess )
    {
    case 1:
    {
        ccParticleGenerator *gp;

        m_proccess++;
        gp = new ccParticleGenerator( &gen[0], &ff[0], &ff[1], 0, 0 );
        m_pos[2] += 50.0f;
        gp->distSW = 0;
        sceVu0CopyVector( gp->pos, m_pos );
        startParticleGenerator( gp );
        break;
    }
    case 2:
        if ( m_count++ == 35 )
        {
            ccParticleGenerator *gp;

            m_proccess++;
            gp = new ccParticleGenerator( &gen[1], &ff[6], 0, 0, 0 );
            gp->distSW = 0;
            sceVu0CopyVector( gp->pos, m_pos );
            startParticleGenerator( gp );
            m_count = 0;
        }
        break;
    case 3:
        if ( m_count++ == 60 )
        {
            ccParticleGenerator *gp;

            m_proccess++;
            gp = new ccParticleGenerator( &gen[1], &ff[3], &ff[2], 0, 0 );
            gp->distSW = 0;
            sceVu0CopyVector( gp->pos, m_pos );
            startParticleGenerator( gp );
            m_count = 0;
        }
        break;
    case 4:
        if ( m_count++ == 20 )
        {
            ccParticleGenerator *gp;

            m_proccess++;
            gp = new ccParticleGenerator( &gen[2], &ff[4], &ff[2], &ff[5], 0 );
            gp->distSW = 0;
            sceVu0CopyVector( gp->pos, m_pos );
            startParticleGenerator( gp );
            m_gp = gp;
        }
        break;
    case 5:
        if ( !ccCheckParticleGenerator( m_gp ) )
        {
            m_gp = 0;
            m_bEnabled = 0;
        }
        break;
    }
}

/*
================
ccBossEffTeraLaser::ccBossEffTeraLaser
================
*/
#ifdef NON_MATCHING // 00474410 __ct__18ccBossEffTeraLaserFPfPfPfPfPFPf_i
ccBossEffTeraLaser::ccBossEffTeraLaser( float *pos, float *dirc, float *scale, float *tpos, int (*funcCB)(float *) )
{
    float posP[4];
    float cpP[4];
    float bpP[4];
    ccStream *ccsc;

    ccsc = ccStream::GetCCSAdrs( "x81" );
    m_cmpLaser = new ccClump( (ccClumpChunk *)ccsc->GetChunk( "CMP_ex8efc3" ) );
    sceVu0CopyVector( m_pos, pos );
    sceVu0CopyVector( m_targetPos, tpos );
    sceVu0CopyVector( m_dirc, dirc );
    sceVu0CopyVector( m_scale, scale );
    m_energyGrow = new ccBossEffEnergyGrow2( pos );
    m_laserBlend = 0.0f;
    cameraGetPos( m_camPos, camID );
    cameraGetView( m_camView, camID );
    ccTransPosW2P( posP, m_pos );
    ccTransPosW2P( cpP, m_camPos );
    sceVu0CopyVector( bpP, posP );
    bpP[1] = cpP[1];
    ccTransPosP2W( m_rotBasePos, bpP );
    m_radius = fabs( bpP[1] - posP[1] );
    m_rot = 0.0f;
    m_actCount = 0;
    m_actProccess = 0;
    m_funcCB = funcCB;
    m_bEnabled = 1;
}
#endif

/*
================
ccBossEffTeraLaser::~ccBossEffTeraLaser
================
*/
ccBossEffTeraLaser::~ccBossEffTeraLaser()
{
    delete m_cmpLaser;
    delete m_energyGrow;
}

/*
================
ccBossEffTeraLaser::Draw
================
*/
void ccBossEffTeraLaser::Draw()
{
    float mat[4][4];
    ccClump *cmpLaser;
    int count;

    cmpLaser = m_cmpLaser;
    count = m_actCount++;
    switch ( m_actProccess )
    {
    case 0:
        m_energyGrow->Draw();
        if ( count >= 170 )
        {
            float cp[4];
            float vp[4];
            float posP[4];

            ccTransPosW2P( posP, m_pos );
            sceVu0CopyVector( cp, posP );
            cp[0] += 200.0f;
            cp[1] -= 2400.0f;
            cp[2] += 30.0f;
            ccTransPosP2W( cp, cp );
            sceVu0CopyVector( vp, posP );
            vp[0] += 70.0f;
            vp[1] -= 2000.0f;
            ccTransPosP2W( vp, vp );
            scFadeDef->EntryFlash( 15, 0x80e0ffff, 0, 0, 512.0f, 384.0f );
            m_actCount = 0;
            m_actProccess++;
        }
        break;
    case 1:
        if ( count >= 15 )
        {
            if ( count < 46 )
            {
                float cp[4];

                sceVu0CopyVector( cp, cmn_bossCam->CamPos );
                cp[2] += 33.333332f;
                if ( cmn_bossCam->ResetFlg == 5 )
                {
                    sceVu0CopyVector( cmn_bossCam->CamPos, cp );
                }
            }
            else if ( count < 61 )
            {
                float oldPos[4];
                float oldView[4];
                float vp[4];

                ccTransPosW2P( oldPos, m_camPos );
                ccTransPosW2P( oldView, m_camView );
                sceVu0CopyVector( vp, cmn_bossCam->CamView );
                ccTransPosW2P( vp, vp );
                vp[1] += ( oldPos[1] - oldView[1] ) / 15.0f;
                ccTransPosP2W( vp, vp );
                if ( cmn_bossCam->ResetFlg == 5 )
                {
                    sceVu0CopyVector( cmn_bossCam->CamView, vp );
                }
            }
            else if ( count >= 90 )
            {
                float tpP[4];
                float cpP[4];
                float vpP[4];

                sceVu0CopyVector( cpP, cmn_bossCam->CamPos );
                sceVu0CopyVector( vpP, cmn_bossCam->CamView );
                ccTransPosW2P( cpP, cpP );
                ccTransPosW2P( vpP, vpP );
                ccTransPosW2P( tpP, m_targetPos );
                sceVu0CopyVector( cpP, tpP );
                cpP[1] -= 2500.0f;
                cpP[2] += 174.0f;
                sceVu0CopyVector( vpP, tpP );
                vpP[1] -= 2000.0f;
                vpP[2] += 186.0f;
                sceVu0CopyVector( m_pos, m_targetPos );
                ccVu0ClearVector( m_dirc );
                m_dirc[0] = -PI / 2.0f;
                ccTransPosP2W( cpP, cpP );
                ccTransPosP2W( vpP, vpP );
                cmn_bossCam->SetFreeCamPosView( cpP, vpP );
                m_actCount = 0;
                m_actProccess++;
            }
        }
        break;
    case 2:
        if ( count == 5 )
        {
            float d[4];
            float param[4];
            ccEffectElement *eff;

            ccVu0ClearVector( d );
            param[0] = 0.0f;
            param[1] = 6.6666665f;
            param[2] = 1000.0f;
            param[3] = 1.0f;
            ccBossEffAutoSamonRingCreate( m_targetPos, d, param, 195 );
            eff = effExplode3( m_targetPos, d, 0.0f, 0 );
            if ( eff )
            {
                eff->SetScaleAnm( 0.0f, 4.0f, 15.0f );
            }
        }
        else if ( count == 25 )
        {
            float d;
            ccEffectElement *eff;
            int i;
            float v[4];
            float p[4];

            ccBossEffExplodeCreate( m_targetPos );
            d = 0.0f;
            for ( i = 0; i < 3; i++ )
            {
                d += 2.0943952f;
                if ( d > PI )
                {
                    d -= PI * 2.0f;
                }
                ccVu0ClearVector( v );
                ccTransPosW2P( p, m_targetPos );
                p[0] += sinf( d ) * 500.0f;
                p[1] += cosf( d ) * 500.0f;
                ccTransPosP2W( p, p );
                eff = effExplode3( p, v, 1.0f, 0 );
                eff->SetScaleAnm( 4.0f, 10.0f, (float)( fabs( ccRandF( 5.0f ) ) * 15.0 ) );
            }
        }
        else if ( count >= 40 )
        {
            float v[4];
            ccEffectElement *eff;

            if ( count == 55 )
            {
                ccBossEffExplode2Create( m_targetPos );
                ccVu0ClearVector( v );
                eff = effExplode3( m_targetPos, v, 1.0f, 0 );
                eff->SetScaleAnm( 4.0f, 10.0f, 15.0f );
            }
            else if ( count == 85 )
            {
                if ( m_funcCB )
                {
                    m_funcCB( m_targetPos );
                }
            }
            m_scale[0] -= 0.083333336f;
            if ( m_scale[0] < 0.0f )
            {
                m_scale[0] = 0.0f;
                m_actCount = 0;
                m_actProccess++;
            }
            m_scale[1] = m_scale[0];
        }
        {
            float posP[4];

            ccTransPosW2P( posP, m_targetPos );
            posP[2] += m_scale[2] * 2000.0f;
        }
        break;
    case 3:
        if ( count == 60 )
        {
            m_bEnabled = 0;
        }
        break;
    }
    if ( m_actProccess != 0 )
    {
        sceVu0UnitMatrix( mat );
        mat[0][0] = m_scale[0];
        mat[1][1] = m_scale[1];
        mat[2][2] = m_scale[2];
        sceVu0RotMatrixX( mat, mat, -PI / 2.0f );
        sceVu0RotMatrixX( mat, mat, m_dirc[0] );
        sceVu0RotMatrixY( mat, mat, m_dirc[1] );
        sceVu0RotMatrixZ( mat, mat, m_dirc[2] );
        sceVu0CopyVector( mat[3], m_pos );
        ccSetCoordMatrix( cmpLaser, mat );
        cmpLaser->Draw();
    }
}

/*
================
ccBossEffLaserRain2::ccBossEffLaserRain2
================
*/
ccBossEffLaserRain2::ccBossEffLaserRain2( float *tpos, float range, float (*posTbl)[4], int posTblNum )
{
    int i;
    ccStream *ccscEff;

    ccscEff = ccStream::GetCCSAdrs( "xeffect" );
    m_laserBlue = new ccObj( (ccObjChunk *)ccscEff->GetChunk( "OBJ_ex31les1" ) );
    ccSetModelAlphaBlend( m_laserBlue->model );
    m_laserWhite = new ccObj( (ccObjChunk *)ccscEff->GetChunk( "OBJ_ex31les0" ) );
    m_anmHead = new ccAnm;
    m_anmHead->SetAnm( ccscEff, "ANM_ex31les3", 0 );
    m_anmHead->SetBlendType( 1 );
    m_cmpHead = new ccClump( (ccClumpChunk *)ccscEff->GetChunk( "CMP_ex31les3" ) );
    sceVu0CopyVector( m_targetPos, tpos );
    m_range = range;
    m_laserNum = posTblNum;
    m_laserTbl = new LASER_T[m_laserNum];
    for ( i = 0; i < m_laserNum; i++ )
    {
        sceVu0CopyVector( m_laserTbl[i].sp, posTbl[i] );
        _Init( &m_laserTbl[i] );
        m_laserTbl[i].status = 3;
    }
    _Entry( 4 );
    m_actCount = 0;
    m_bEnabled = 1;
}

/*
================
ccBossEffLaserRain2::~ccBossEffLaserRain2
================
*/
ccBossEffLaserRain2::~ccBossEffLaserRain2()
{
    delete m_laserBlue;
    delete m_laserWhite;
    delete m_anmHead;
    delete m_cmpHead;
    if ( m_laserNum > 1 )
    {
        delete[] m_laserTbl;
    }
    else
    {
        delete m_laserTbl;
    }
}

/*
================
ccBossEffLaserRain2::Draw
================
#ifdef NON_MATCHING // 004753a0 Draw__19ccBossEffLaserRain2Fv OPEN: 35 of 301 words, control flow: retail ends the coAllHit branch with an unconditional b to the loop increment (a continue would add a nop block)
#ifdef NON_MATCHING // 004753a0 Draw__19ccBossEffLaserRain2Fv
void ccBossEffLaserRain2::Draw()
{
    LASER_T *tbl;
    LASER_T::CONNECTION_T *co;
    float mat[4][4];
    ccObj *laserWhite;
    ccObj *laserBlue;
    ccAnm *anmHead;
    ccClump *cmpHead;
    int coAllHit;
    int laserAllHit;
    int count;
    int laserNum;
    int i;
    int k;
    float cpP[4];
    float npP[4];
    float rotY;
    float rotZ;

    anmHead = m_anmHead;
    cmpHead = m_cmpHead;
    count = m_actCount++;
    laserNum = m_laserNum;
    laserWhite = m_laserWhite;
    laserBlue = m_laserBlue;
    tbl = m_laserTbl;
    for ( i = 0; i < laserNum; i++ )
    {
        if ( tbl->status < 2 )
        {
            coAllHit = 1;
            co = tbl->co;
            for ( k = 0; k < 15; k++ )
            {
                if ( co->coStatus != 1 && ( co + 1 )->coStatus != 1 )
                {
                    if ( co->coStatus != 1 )
                    {
                        sceVu0CopyMatrix( mat, tbl->coMat );
                    }
                    else
                    {
                        ccTransPosW2P( cpP, co->pos );
                        ccTransPosW2P( npP, ( co + 1 )->pos );
                        rotY = atan2f( cpP[2] - npP[2], ccGetDist( cpP, npP ) );
                        rotZ = ccGetDirc( cpP, npP );
                        sceVu0UnitMatrix( mat );
                        mat[2][2] = ccGetDist3D( cpP, npP ) / 2000.0f;
                        sceVu0RotMatrixX( mat, mat, -PI / 2 );
                        sceVu0RotMatrixX( mat, mat, rotY );
                        sceVu0RotMatrixZ( mat, mat, rotZ );
                    }
                    sceVu0AddVector( co->pos, co->pos, tbl->velocity );
                    if ( co->pos[2] <= 0.0f )
                    {
                        co->coStatus = 1;
                        co->pos[2] = 0.0f;
                        tbl->status = 1;
                        if ( k == 0 && ( i & 3 ) == 0 )
                        {
                            _LaserHit( tbl );
                        }
                    }
                    else
                    {
                        coAllHit = 0;
                    }
                    sceVu0TransMatrix( mat, mat, co->pos );
                    ccSetCoordMatrix( laserWhite, mat );
                    laserWhite->SetTransparency( co->transparency );
                    laserWhite->Draw( 1.0f );
                    ccDrawEnv::active->SetFogBlend( 50.0f, 0xff0000 );
                    ccSetCoordMatrix( laserBlue, mat );
                    laserBlue->SetTransparency( co->transparency );
                    laserBlue->Draw( 1.0f );
                    ccDrawEnv::active->ResetFogBlend();
                }
                co++;
            }
            if ( tbl->status != 1 )
            {
                sceVu0UnitMatrix( mat );
                sceVu0TransMatrix( mat, mat, tbl->co[0].pos );
                sceVu0MulMatrix( mat, mat, tbl->headMat );
                anmHead->Animate();
                ccSetCoordMatrix( anmHead, mat );
                anmHead->Draw();
                sceVu0UnitMatrix( mat );
                sceVu0TransMatrix( mat, mat, tbl->co[0].pos );
                sceVu0MulMatrix( mat, mat, tbl->headMat2 );
                ccSetCoordMatrix( cmpHead, mat );
                cmpHead->Draw();
            }
            if ( coAllHit )
            {
                tbl->status = 3;
            }
        }
        tbl++;
    }
    if ( ( count & 3 ) == 0 )
    {
        _Entry( 8 );
    }
}
#endif

/*
================
ccBossEffLaserRain2::_LaserHit
================
*/
#ifdef NON_MATCHING // 00475860 _LaserHit__19ccBossEffLaserRain2FPQ219ccBossEffLaserRain27LASER_T
void ccBossEffLaserRain2::_LaserHit( ccBossEffLaserRain2::LASER_T *p )
{
    float v[4];
    float r[4];
    ccEffectElement *eff;

    ccVu0ClearVector( v );
    eff = effExplode3( p->ep, v, 1.0f, -1 );
    eff->SetScaleAnm( 1.0f, 4.0f, 15.0f );
    if ( m_actCount < 60 )
    {
        ccVu0ClearVector( r );
        r[1] = DEG2RAD( -16384 );
        r[2] = ccRandF( 3.14159265f );
        effRadiateSomething2( p->ep, r, 45.0f, 4, 4 );
    }
}
#endif

/*
================
ccBossEffLaserRain2::_Init
================
*/
void ccBossEffLaserRain2::_Init( ccBossEffLaserRain2::LASER_T *p )
{
    float offset[4];
    float tpos[4];
    float spP[4];
    float epP[4];
    float laserLen[4];
    float spd;
    float mat[4][4];
    float len;
    float rotY;
    float rotZ;
    LASER_T::CONNECTION_T *co;
    int k;

    sceVu0CopyVector( tpos, m_targetPos );
    ccVu0ClearVector( offset );
    if ( 0.0f == m_range )
    {
        ccVu0ClearVector( offset );
    }
    else
    {
        float dirc;
        float radius;

        radius = ccRandF( m_range );
        dirc = ccRandF( PI );
        offset[0] = radius * cosf( dirc );
        offset[1] = radius * sinf( dirc );
        offset[2] = 0.0f;
    }
    sceVu0AddVector( p->ep, tpos, offset );
    ccTransPosW2P( spP, p->sp );
    ccTransPosW2P( epP, p->ep );
    ccVu0ClearVector( p->dirc );
    p->dirc[1] = atan2f( spP[2] - epP[2], ccGetDist( spP, epP ) );
    p->dirc[2] = ccGetDirc( spP, epP );
    spd = 200.0f;
    len = 100.0f;
    ccVu0ClearVector( offset );
    offset[0] = spd;
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixY( mat, mat, p->dirc[1] );
    sceVu0RotMatrixZ( mat, mat, p->dirc[2] );
    sceVu0RotMatrixZ( mat, mat, -PI / 2 );
    sceVu0ApplyMatrix( p->velocity, mat, offset );
    rotY = atan2f( epP[2] - spP[2], ccGetDist( spP, epP ) );
    rotZ = ccGetDirc( epP, spP );
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixY( mat, mat, rotY );
    sceVu0RotMatrixZ( mat, mat, rotZ );
    sceVu0RotMatrixZ( mat, mat, -PI / 2 );
    ccVu0ClearVector( laserLen );
    laserLen[0] = len;
    sceVu0ApplyMatrix( laserLen, mat, laserLen );
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixX( mat, mat, rotY );
    sceVu0RotMatrixZ( mat, mat, rotZ );
    sceVu0UnitMatrix( p->headMat );
    sceVu0RotMatrixX( p->headMat, p->headMat, PI / 2 );
    sceVu0MulMatrix( p->headMat, mat, p->headMat );
    sceVu0UnitMatrix( p->headMat2 );
    p->headMat2[0][0] = p->headMat2[1][1] = 2.0f;
    p->headMat2[2][2] = 3.0f;
    sceVu0RotMatrixX( p->headMat2, p->headMat2, -PI / 2 );
    sceVu0MulMatrix( p->headMat2, mat, p->headMat2 );
    sceVu0UnitMatrix( p->coMat );
    p->coMat[2][2] = len / 2000.0f;
    sceVu0RotMatrixX( p->coMat, p->coMat, -PI / 2 );
    sceVu0RotMatrixX( p->coMat, p->coMat, rotY );
    sceVu0RotMatrixZ( p->coMat, p->coMat, rotZ );
    sceVu0CopyVector( p->co[0].pos, p->sp );
    p->co[0].transparency = 1.0f;
    p->co[0].coStatus = 0;
    co = &p->co[1];
    for ( k = 1; k < 16; k++ )
    {
        co->transparency = 1.0f - (float)k / 16.0f;
        co->coStatus = 0;
        sceVu0AddVector( co->pos, ( co - 1 )->pos, laserLen );
        co++;
    }
    p->status = 0;
}

/*
================
ccBossEffLaserRain2::_Entry
================
*/
#ifdef NON_MATCHING // 00475d80 _Entry__19ccBossEffLaserRain2Fi
void ccBossEffLaserRain2::_Entry( int num )
{
    LASER_T *p;
    int index;
    int i;
    int k;

    p = m_laserTbl;
    index = 0;
    for ( i = 0; i < num; i++ )
    {
        for ( k = index; k < m_laserNum; k++ )
        {
            if ( p[k].status == 3 )
            {
                _Init( &p[k] );
                index = k + 1;
                break;
            }
        }
    }
}
#endif

/*
================
ccBossEffLaserRain::ccBossEffLaserRain
================
*/
ccBossEffLaserRain::ccBossEffLaserRain( float *tpos )
{
    int i;
    ccStream *ccscEff;

    ccscEff = ccStream::GetCCSAdrs( "xeffect" );
    m_laserBlue = new ccObj( (ccObjChunk *)ccscEff->GetChunk( "OBJ_ex31les1" ) );
    ccSetModelAlphaBlend( m_laserBlue->model );
    m_laserWhite = new ccObj( (ccObjChunk *)ccscEff->GetChunk( "OBJ_ex31les0" ) );
    m_anmHead = new ccAnm;
    m_anmHead->SetAnm( ccscEff, "ANM_ex31les3", 0 );
    m_anmHead->SetBlendType( 1 );
    m_cmpHead = new ccClump( (ccClumpChunk *)ccscEff->GetChunk( "CMP_ex31les3" ) );
    sceVu0CopyVector( m_targetPos, tpos );
    for ( i = 0; i < 32; i++ )
    {
        _Init( &m_laserTbl[i] );
        m_laserTbl[i].status = 3;
    }
    _Entry( 4 );
    m_actCount = 0;
    m_bEnabled = 1;
}

/*
================
ccBossEffLaserRain::~ccBossEffLaserRain
================
*/
ccBossEffLaserRain::~ccBossEffLaserRain()
{
    delete m_laserWhite;
    delete m_laserBlue;
    delete m_anmHead;
    delete m_cmpHead;
}

/*
================
ccBossEffLaserRain::_LaserHit
================
*/
#ifdef NON_MATCHING // 00476700 _LaserHit__18ccBossEffLaserRainFPQ218ccBossEffLaserRain7LASER_T
void ccBossEffLaserRain::_LaserHit( ccBossEffLaserRain::LASER_T *p )
{
    float v[4];
    float r[4];
    ccEffectElement *eff;

    ccVu0ClearVector( v );
    eff = effExplode3( p->ep, v, 1.0f, -1 );
    eff->SetScaleAnm( 1.0f, 4.0f, 15.0f );
    if ( m_actCount < 60 )
    {
        ccVu0ClearVector( r );
        r[1] = DEG2RAD( -16384 );
        r[2] = ccRandF( 3.14159265f );
        effRadiateSomething2( p->ep, r, 45.0f, 4, 4 );
    }
}
#endif

/*
================
ccBossEffLaserRain::_Init
================
*/
void ccBossEffLaserRain::_Init( ccBossEffLaserRain::LASER_T *p )
{
    float offset[4];
    float tpos[4];
    float spP[4];
    float epP[4];
    float laserLen[4];
    float spd;
    float mat[4][4];
    float len;
    float rotY;
    float rotZ;
    LASER_T::CONNECTION_T *co;
    int k;

    sceVu0CopyVector( tpos, m_targetPos );
    ccVu0ClearVector( offset );
    {
        float dirc;
        float radius;

        radius = ccRandF( 2000.0f );
        dirc = ccRandF( PI );
        offset[0] = radius * cosf( dirc );
        offset[1] = radius * sinf( dirc );
        offset[2] = 1000.0f;
    }
    sceVu0AddVector( p->sp, tpos, offset );
    {
        float dirc;
        float radius;

        radius = ccRandF( 1000.0f );
        dirc = ccRandF( PI );
        offset[0] = radius * cosf( dirc );
        offset[1] = radius * sinf( dirc );
        offset[2] = 0.0f;
    }
    sceVu0AddVector( p->ep, tpos, offset );
    ccTransPosW2P( spP, p->sp );
    ccTransPosW2P( epP, p->ep );
    ccVu0ClearVector( p->dirc );
    p->dirc[1] = atan2f( spP[2] - epP[2], ccGetDist( spP, epP ) );
    p->dirc[2] = ccGetDirc( spP, epP );
    spd = 200.0f;
    len = 100.0f;
    ccVu0ClearVector( offset );
    offset[0] = spd;
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixY( mat, mat, p->dirc[1] );
    sceVu0RotMatrixZ( mat, mat, p->dirc[2] );
    sceVu0RotMatrixZ( mat, mat, -PI / 2 );
    sceVu0ApplyMatrix( p->velocity, mat, offset );
    rotY = atan2f( epP[2] - spP[2], ccGetDist( spP, epP ) );
    rotZ = ccGetDirc( epP, spP );
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixY( mat, mat, rotY );
    sceVu0RotMatrixZ( mat, mat, rotZ );
    sceVu0RotMatrixZ( mat, mat, -PI / 2 );
    ccVu0ClearVector( laserLen );
    laserLen[0] = len;
    sceVu0ApplyMatrix( laserLen, mat, laserLen );
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixX( mat, mat, rotY );
    sceVu0RotMatrixZ( mat, mat, rotZ );
    sceVu0UnitMatrix( p->headMat );
    sceVu0RotMatrixX( p->headMat, p->headMat, PI / 2 );
    sceVu0MulMatrix( p->headMat, mat, p->headMat );
    sceVu0UnitMatrix( p->headMat2 );
    p->headMat2[0][0] = p->headMat2[1][1] = 2.0f;
    p->headMat2[2][2] = 3.0f;
    sceVu0RotMatrixX( p->headMat2, p->headMat2, -PI / 2 );
    sceVu0MulMatrix( p->headMat2, mat, p->headMat2 );
    sceVu0UnitMatrix( p->coMat );
    p->coMat[2][2] = len / 2000.0f;
    sceVu0RotMatrixX( p->coMat, p->coMat, -PI / 2 );
    sceVu0RotMatrixX( p->coMat, p->coMat, rotY );
    sceVu0RotMatrixZ( p->coMat, p->coMat, rotZ );
    sceVu0CopyVector( p->co[0].pos, p->sp );
    p->co[0].transparency = 1.0f;
    p->co[0].coStatus = 0;
    co = &p->co[1];
    for ( k = 1; k < 16; k++ )
    {
        co->transparency = 1.0f - (float)k / 16.0f;
        co->coStatus = 0;
        sceVu0AddVector( co->pos, ( co - 1 )->pos, laserLen );
        co++;
    }
    p->status = 0;
}

/*
================
ccBossEffLaserRain::_Entry
================
*/
#ifdef NON_MATCHING // 00476c70 _Entry__18ccBossEffLaserRainFi
void ccBossEffLaserRain::_Entry( int num )
{
    LASER_T *p;
    int index;
    int i;
    int k;

    p = m_laserTbl;
    index = 0;
    for ( i = 0; i < num; i++ )
    {
        for ( k = index; k < 32; k++ )
        {
            if ( p[k].status == 3 )
            {
                _Init( &p[k] );
                index = k + 1;
                break;
            }
        }
    }
}
#endif

/*
================
ccBossEffPhantom::ccBossEffPhantom
================
*/
ccBossEffPhantom::ccBossEffPhantom( float *pos, float dirc )
{
    ELEMENT_T *tbl;
    ccParticleGenerator *gp;
    ccParticleGeneratorParam *gen;
    ccParticleForceFieldParam *ff;
    float r;
    float rad;
    float offset[4];
    float cp[4];
    float mat[4][4];
    float posP[4];
    ccStream *ccscPtcl;
    float vp[4];

    tbl = m_elements;
    gen = g_phantomGen;
    ff = g_phantomFF;
    ccTransPosW2P( posP, pos );
    ccVu0ClearVector( offset );
    offset[0] = 1500.0f;
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixZ( mat, mat, dirc );
    sceVu0ApplyMatrix( offset, mat, offset );
    sceVu0AddVector( cp, posP, offset );
    ccTransPosP2W( cp, cp );
    cp[2] = 500.0f;
    m_camDirc = dirc;
    ELEMENT_RADIUS = 400.0f;
    m_radius = ELEMENT_RADIUS;
    sceVu0CopyVector( m_pos, pos );
    sceVu0CopyVector( m_basePos, pos );
    ccTransPosW2P( m_posP, pos );
    m_actCount = 0;
    m_actProccess = 0;
    m_firstExplodeFlag = 0;
    for ( int i = 0; i < 14; i++ )
    {
        gp = new ccParticleGenerator( gen, ff, 0, 0, 0 );
        if ( gp )
        {
            gp->pTexMod = ( i & 7 ) + 0x6d;
            gp->SyncPos( tbl->pos );
            startParticleGenerator( gp );
            gp->pauseFlag = 1;
        }
        tbl->gp = gp;
        tbl++;
    }
    r = m_radius;
    ccVu0ClearVector( offset );
    tbl = m_elements;
    for ( int i = 0; i < 8; i++ )
    {
        rad = PI / 4.0f * (float)i;
        if ( rad > PI )
        {
            rad -= PI * 2.0f;
        }
        tbl->rot = rad;
        offset[0] = r * cosf( rad );
        offset[1] = r * sinf( rad );
        offset[2] = 200.0f;
        sceVu0AddVector( tbl->pos, pos, offset );
        sceVu0CopyVector( tbl->basePos, tbl->pos );
        tbl->gp->pauseFlag = 0;
        tbl->interval = i * 15;
        tbl->colorIndex = i & 7;
        tbl->status = 0;
        tbl++;
    }
    ccscPtcl = ccStream::GetCCSAdrs( "particle" );
    m_scale = 1000.0f;
    m_corona = new ccEff( ccscPtcl, "EFF_x000", 1 );
    m_corona->tex.clutChunk = (ccClutChunk *)ccscPtcl->GetChunkAdrsF( "CLT_x000c7", 0 );
    if ( cmn_bossCam )
    {
        sceVu0CopyVector( m_camPos, cp );
        sceVu0CopyVector( cp, m_pos );
        cmn_bossCam->SetMode( 5, 0.0f, 0, 0 );
        cmn_bossCam->SetFreeCamPosView( cp, vp );
    }
    m_bEnabled = 1;
}

/*
================
ccBossEffPhantom::~ccBossEffPhantom
================
*/
ccBossEffPhantom::~ccBossEffPhantom()
{
    delete m_corona;
}

/*
================
ccBossEffPhantom::InitRadiateParam
================
*/
#ifdef NON_MATCHING // 00477270 InitRadiateParam__16ccBossEffPhantomFv
void ccBossEffPhantom::InitRadiateParam()
{
    float d;
    ELEMENT_T *tbl;
    float mat[4][4];

    tbl = m_elements;
    d = 0.0f;
    for ( int i = 0; i < 14; i++ )
    {
        sceVu0CopyVector( tbl->pos, m_pos );
        tbl->gp->pauseFlag = 0;
        tbl++;
    }
    tbl = m_elements;
    for ( int i = 0; i < 4; i++ )
    {
        sceVu0UnitMatrix( mat );
        ccVu0ClearVector( tbl->velocity );
        tbl->velocity[0] = 20.0f;
        sceVu0RotMatrixZ( mat, mat, d );
        sceVu0ApplyMatrix( tbl->velocity, mat, tbl->velocity );
        d += PI / 2.0f;
        if ( d > PI )
        {
            d -= PI * 2.0f;
        }
        tbl++;
    }
    ccVu0ClearVector( tbl->velocity );
    tbl->velocity[2] = 20.0f;
    tbl++;
    ccVu0ClearVector( tbl->velocity );
    tbl->velocity[2] = -20.0f;
    tbl++;
    d = PI / 4.0f;
    for ( int i = 0; i < 2; i++ )
    {
        sceVu0UnitMatrix( mat );
        ccVu0ClearVector( tbl->velocity );
        tbl->velocity[0] = 20.0f;
        sceVu0RotMatrixY( mat, mat, PI / 4.0f );
        sceVu0RotMatrixZ( mat, mat, d );
        sceVu0ApplyMatrix( tbl->velocity, mat, tbl->velocity );
        tbl++;
        sceVu0ScaleVector( tbl->velocity, tbl[-1].velocity, -1.0f );
        tbl++;
        sceVu0CopyVector( tbl->velocity, tbl[-1].velocity );
        tbl->velocity[2] *= -1.0f;
        tbl++;
        sceVu0ScaleVector( tbl->velocity, tbl[-1].velocity, -1.0f );
        d += PI / 2.0f;
        if ( d > PI )
        {
            d -= PI * 2.0f;
        }
        tbl++;
    }
    m_radiateTime = 25;
}
#endif

/*
================
ccBossEffPhantom::ChangePtclGenerator
================
*/
#ifdef NON_MATCHING // 00477520 ChangePtclGenerator__16ccBossEffPhantomFv
void ccBossEffPhantom::ChangePtclGenerator()
{
    ccParticleGeneratorParam *gen;
    ccParticleForceFieldParam *ff;
    ccBossEffPhantom::ELEMENT_T *elm;
    int index;
    int i;
    ccParticleGenerator *gp;

    gen = &g_phantomGen[1];
    ff = g_phantomFF;
    elm = m_elements;
    for ( index = 0; index < 14; index++ )
    {
        if ( elm->gp != 0 )
        {
            elm->gp->pauseFlag = 0;
            elm->gp->ParticleDelete();
        }
        elm->gp = 0;
        elm++;
    }
    elm = m_elements;
    for ( i = 0; i < 14; i += 2 )
    {
        gp = new ccParticleGenerator( gen, ff, 0, 0, 0 );
        if ( gp != 0 )
        {
            gp->pSyncFlag = 1;
            gp->pTexMod = ( i & 7 ) + 109;
            gp->syncPosType = 0;
            gp->syncPos = elm->pos;
            startParticleGenerator( gp );
            elm->gp = gp;
        }
        elm++;
    }
}
#endif

// invented: the debug info records no locals for the loop; retail loads the table pointer as an argument
inline void ccBossEffPhantom::InitFall( ELEMENT_T *tbl )
{
    int i;

    for ( i = 0; i < 14; i++ )
    {
        ccVu0ClearVector( tbl->velocity );
        tbl->velocity[2] = -100.0f;
        tbl->interval = i / 2 * 5;
        tbl->status = 3;
        tbl->colorIndex = i & 7;
        tbl++;
    }
}

/*
================
ccBossEffPhantom::Draw
================
*/
void ccBossEffPhantom::Draw()
{
    ELEMENT_T *tbl;
    float radius;
    int tblNum;
    float mat[4][4];
    float offset[4];
    float posP[4];
    ccBossCam *cam;
    float camView[4];

    tbl = m_elements;
    radius = m_radius;
    tblNum = 8;
    cam = cmn_bossCam;
    sceVu0CopyVector( camView, m_pos );
    sceVu0CopyVector( posP, m_posP );
    switch ( m_actProccess )
    {
    case 0:
        if ( m_actCount++ > 30 )
        {
            m_actCount = 0;
            m_actProccess++;
        }
        if ( cam )
        {
            cam->SetFreeCamPosView( m_camPos, camView );
        }
        break;
    case 1:
    case 2:
        while ( tblNum-- )
        {
            sceVu0UnitMatrix( mat );
            ccVu0ClearVector( offset );
            sceVu0RotMatrixZ( mat, mat, tbl->rot );
            offset[0] = radius;
            sceVu0ApplyMatrix( offset, mat, offset );
            sceVu0AddVector( tbl->pos, posP, offset );
            ccTransPosP2W( tbl->pos, tbl->pos );
            tbl->rot += 0.05235988f;
            if ( tbl->rot > PI )
            {
                tbl->rot -= 6.2831855f;
            }
            tbl++;
        }
        m_posP[2] += 66.666664f;
        if ( m_actProccess == 1 && m_posP[2] > 2000.0f )
        {
            m_actProccess++;
        }
        else if ( m_actProccess == 2 )
        {
            m_radius -= ELEMENT_RADIUS / 60.0f;
            if ( m_radius < 0.0f )
            {
                m_radius = 0.0f;
                m_actProccess++;
                m_camPos[2] = 5000.0f;
            }
        }
        ccTransPosP2W( m_pos, m_posP );
        if ( m_actProccess == 2 && m_pos[2] > 2000.0f )
        {
            m_camPos[2] = 2500.0f;
            camView[2] -= 200.0f;
        }
        if ( cam )
        {
            cam->SetFreeCamPosView( m_camPos, camView );
        }
        break;
    case 3:
        {
            float dirc[4];
            float param[4];
            float s;
            ccEff *eff;

            eff = m_corona;
            eff->scaleX = eff->scaleY = m_scale;
            eff->SetRenderState( S_ZENABLE, 0 );
            eff->color = 0x80e0ffff;
            eff->Draw( m_pos, 0 );
            s = m_scale;
            s -= 100.0f;
            if ( s < 0.0f )
            {
                ccVu0ClearVector( dirc );
                param[0] = 0.0f;
                param[1] = 0.6666667f;
                param[2] = 10.0f;
                s = 0.0f;
                ccBossEffAutoSamonRingCreate( m_pos, dirc, param, 195 );
                InitRadiateParam();
                m_actCount = 0;
                m_actProccess++;
        }
        m_scale = s;
        }
        break;
    case 4:
        {
            int cnt;

            cnt = m_radiateTime;
            if ( cnt )
            {
                cnt--;
                tblNum = 14;
                while ( tblNum-- )
                {
                    ccTransPosW2P( posP, tbl->pos );
                    sceVu0AddVector( posP, posP, tbl->velocity );
                    ccTransPosP2W( tbl->pos, posP );
                    tbl++;
                }
        }
        else
        {
            if ( m_actCount++ == 30 )
            {
                InitFall( m_elements );
                ChangePtclGenerator();
                m_actCount = 0;
                m_actProccess++;
            }
        }
        m_radiateTime = cnt;
        }
        break;
    case 5:
        {
            ccEffectElement *eff;
            int idTbl[8] = { 2, 1, 0, 3, 4, 5, 1, 2 };
            float spd[4];
            int bAllEnd;
            float v[4];

            bAllEnd = 1;
            ccVu0ClearVector( spd );
            tblNum = 14;
            while ( tblNum-- )
            {
                if ( tbl->status == 3 && tbl->interval-- == 0 )
                {
                    tbl->status = 2;
                }
                else if ( tbl->status == 2 )
                {
                    ccTransPosW2P( posP, tbl->pos );
                    sceVu0AddVector( posP, posP, tbl->velocity );
                    ccTransPosP2W( tbl->pos, posP );
                    tbl->velocity[2] -= 5.0f;
                    if ( posP[2] < 0.0f )
                    {
                        eff = effExplode3( tbl->pos, spd, 1.0f, idTbl[tbl->colorIndex] );
                        if ( eff )
                        {
                            eff->SetScaleAnm( 1.0f, 4.0f, 15.0f );
                        }
                        ccSeOnNote( 35, 55 );
                        ccSeOn( 40 );
                        if ( tbl->gp )
                        {
                            tbl->gp->ParticleDelete();
                        }
                        tbl->status = 5;
                        if ( cam )
                        {
                            v[0] = 30.0f;
                            v[1] = 15.0f;
                            v[2] = 20.0f;
                            v[3] = 1.0f;
                            cam->QuakeCam( v );
                        }
                    }
                }
                if ( tbl->status != 5 )
                {
                    bAllEnd = 0;
                }
                tbl++;
        }
        switch ( m_actCount++ )
        {
        case 11:
        case 20:
        case 23:
        case 27:
            ccSeOn( 57 );
            break;
        }
        if ( cam )
        {
            camView[2] -= 200.0f;
            cam->SetFreeCamPosView( m_camPos, camView );
        }
        m_pos[2] -= 100.0f;
        if ( m_elements[0].pos[2] < 1000.0f )
        {
            float mat[4][4];
            float offset[4];
            float posP[4];

            m_camPos[2] = 100.0f;
            m_pos[2] = 200.0f;
            ccVu0ClearVector( offset );
            sceVu0UnitMatrix( mat );
            ccTransPosW2P( posP, m_basePos );
            offset[0] = 1000.0f;
            sceVu0RotMatrixZ( mat, mat, m_camDirc );
            sceVu0ApplyMatrix( offset, mat, offset );
            sceVu0AddVector( m_camPos, posP, offset );
            ccTransPosP2W( m_camPos, m_camPos );
            m_camPos[2] = 100.0f;
            m_pos[2] = 300.0f;
        }
        if ( m_firstExplodeFlag == 0 )
        {
            float r[4];
            int fallNum;
            int i;

            fallNum = 0;
            tbl = m_elements;
            for ( i = 0; i < 14; i++ )
            {
                if ( tbl->status == 5 )
                {
                    fallNum++;
                }
                tbl++;
            }
            if ( fallNum >= 3 )
            {
                ccVu0ClearVector( r );
                r[1] = DEG2RAD( -16384 );
                effRadiateSomething2( m_pos, r, 45.0f, 4, 16 );
                ccBossEffExplode2Create( m_basePos );
                m_firstExplodeFlag = 1;
            }
        }
        if ( bAllEnd )
        {
            m_actCount = 0;
            m_actProccess++;
        }
        }
        break;
    case 6:
        if ( m_actCount++ == 25 )
        {
            cam->SetMode( 6, 0.0f, 0, 0 );
            m_bEnabled = 0;
        }
        break;
    }
}

// invented: retail has no out-of-line copy; the particle burst starts from the constructor
inline ccBossEffEruption::ccBossEffEruption( float *pos, short tex )
{
    ccParticleGeneratorParam *gen;
    ccParticleForceFieldParam *ff;
    ccParticleGenerator *gp;
    float v[4];

    gen = &g_eruptionGenerator;
    ff = g_eruptionForceField;
    gp = new ccParticleGenerator( gen, ff, ff + 1, 0, 0 );
    sceVu0CopyVector( gp->pos, pos );
    ccVu0ClearVector( v );
    sceVu0CopyVector( gp->offset, v );
    gp->pTexMod = tex;
    startParticleGenerator( gp );
}

/*
================
ccBossEffEruptionCreate
================
*/
#ifdef NON_MATCHING // 00477fb0 ccBossEffEruptionCreate__FPfsff
int ccBossEffEruptionCreate( float *pos, short tex, float , float )
{
    ccBossEffEruption *eruption;

    eruption = new ccBossEffEruption( pos, tex );
    return ccBossEffEntry( eruption );
}
#endif

/*
================
ccBossEffThunderCreate
================
*/
int ccBossEffThunderCreate( float *pos )
{
    ccParticleForceFieldParam *ff;
    ccParticleGenerator *gp;

    ff = g_thunderForceField;
    gp = new ccParticleGenerator( &g_thunderGenerator, ff++, ff, 0, 0 );
    sceVu0CopyVector( gp->pos, pos );
    startParticleGenerator( gp );
    return -1;
}

/*
================
ccBossEffSamonRingCreate
================
*/
int ccBossEffSamonRingCreate( float *pos, float *rot, float *scale, int mode )
{
    return ccBossEffEntry( new ccEffSamonRing( pos, rot, scale, mode ) );
}

/*
================
ccBossEffIceMissileCreate
================
*/
int ccBossEffIceMissileCreate( float (*Bdata)[4], int flg, int (*cbFunc)(float *, int), ccBossCam *Cam )
{
    return ccBossEffEntry( new ccBossEffIceMissile( Bdata, flg, cbFunc, Cam ) );
}

/*
================
ccBossEffLightningMissileCreate
================
*/
int ccBossEffLightningMissileCreate( float (*Bdata)[4], int flg, int (*cbFunc)(float *, int), ccBossCam *Cam )
{
    return ccBossEffEntry( new ccBossEffLightningMissile( Bdata, flg, cbFunc, Cam ) );
}

/*
================
ccBossEffBlazeMissileCreate
================
*/
int ccBossEffBlazeMissileCreate( float (*Bdata)[4], int flg, int (*cbFunc)(float *, int), ccBossCam *Cam )
{
    return ccBossEffEntry( new ccBossEffBlazeMissile( Bdata, flg, cbFunc, Cam ) );
}

/*
================
ccBossEffMeteoriteMissileCreate
================
*/
int ccBossEffMeteoriteMissileCreate( float (*Bdata)[4], float ren, int IN, int OUT, int (*cbFunc)(float *), ccBossCam *Cam )
{
    return ccBossEffEntry( new ccBossEffMeteoriteMissile( Bdata, ren, IN, OUT, cbFunc, Cam ) );
}

/*
================
ccBossEffThunderboltCreate
================
*/
int ccBossEffThunderboltCreate( float *vec, int time, int ran, short num, ThunderData *dat )
{
    return ccBossEffEntry( new ccBossEffThunderbolt( vec, time, ran, num, dat ) );
}

// retail expands the constructor in HellSpecialExpressCreate
inline HellSpecialExpress::HellSpecialExpress( float *pos, HeDataSet *dataSet )
{
    Clear();
    Init( pos, dataSet );
}

/*
================
HellSpecialExpressCreate
================
*/
#ifdef NON_MATCHING // 00478720 HellSpecialExpressCreate__FPfP9HeDataSet
int HellSpecialExpressCreate( float *pos, HeDataSet *func )
{
    return ccBossEffEntry( new HellSpecialExpress( pos, func ) );
}
#endif

// invented: retail has no out-of-line copy; the Create function inlines it
inline ccBossEffWaveShock::ccBossEffWaveShock( float *vp, float s )
{
    ccStream *ccsc;

    ccsc = ccStream::GetCCSAdrs( "xeffect" );
    sceVu0CopyVector( pos, vp );
    ccVu0ClearVector( dirc );
    scale = s;
    anm = new ccAnm;
    anm->SetAnm( (ccAnmChunk *)ccsc->GetChunkAdrsF( "ANM_ex31lhit", 0 ), 0 );
    m_bEnabled = 1;
    ccBossEffEruptionCreate( pos, 158, 0.0f, 0.0f );
}

/*
================
ccBossEffWaveShockCreate
================
*/
#ifdef NON_MATCHING // 00478820 ccBossEffWaveShockCreate__FPfPff
int ccBossEffWaveShockCreate( float *pos, float *, float scale )
{
    ccSeOn3DNote( 36, pos, 60 );
    ccSeOn3DNote( 68, pos, 60 );
    ccSeOn3DNote( 56, pos, 60 );
    return ccBossEffEntry( new ccBossEffWaveShock( pos, scale ) );
}
#endif

/*
================
ccBossEffMagicSquareCreate
================
*/
#ifdef NON_MATCHING // 00478b10 ccBossEffMagicSquareCreate__FPfi
int ccBossEffMagicSquareCreate( float *pos, int Mode )
{
    float POS[4];
    float tpos[4];
    float trot[4];
    float Mat[4][4];
    ccParticleGenerator *gp;
    ccParticleGenerator *gp2;
    ccParticleGenerator *gp3;
    int time;
    int delay;

    gp3 = gp2 = gp = 0;
    sceVu0CopyVector( POS, pos );
    ccVu0ClearVector( trot );
    ccVu0ClearVector( tpos );
    sceVu0UnitMatrix( Mat );
    sceVu0CopyVector( tpos, POS );
    tpos[1] += 10.0f;
    switch ( Mode )
    {
    case 0:
        ccSeOn3D( 228, POS );
        gp2 = new ccParticleGenerator( &MagicSquareGenerator[1], &MagicSquareForceField[2], 0, 0, 0 );
        gp = new ccParticleGenerator( &MagicSquareGenerator[7], &MagicSquareForceField[10], &MagicSquareForceField[1], 0, 0 );
        gp3 = new ccParticleGenerator( &MagicSquareGenerator[0], &MagicSquareForceField[0], &MagicSquareForceField[12], 0, 0 );
        if ( gp3 )
        {
            gp3->distSW = 0;
        }
        if ( gp3 )
        {
            sceVu0CopyVector( gp3->pos, POS );
        }
        if ( gp3 )
        {
            startParticleGenerator( gp3 );
        }
        time = 80;
        delay = 10;
        break;
    case 1:
        if ( game->field >= 4 && game->field <= 8 )
        {
            ccSeOn3D( 68, POS );
        }
        else
        {
            ccSeOn3DNote( 41, POS, 57 );
        }
        gp = new ccParticleGenerator( &MagicSquareGenerator[2], &MagicSquareForceField[3], &MagicSquareForceField[4], 0, 0 );
        POS[2] = 350.0f;
        if ( gp3 )
        {
            gp3->distSW = 0;
        }
        if ( gp3 )
        {
            sceVu0CopyVector( gp3->pos, POS );
        }
        if ( gp3 )
        {
            startParticleGenerator( gp3 );
        }
        time = 60;
        delay = 10;
        break;
    case 2:
        time = 80;
        delay = 10;
        ccSeOn3DNote( 35, POS, 48 );
        gp2 = new ccParticleGenerator( &MagicSquareGenerator[6], &MagicSquareForceField[8], &MagicSquareForceField[7], 0, 0 );
        gp = new ccParticleGenerator( &MagicSquareGenerator[5], &MagicSquareForceField[6], &MagicSquareForceField[10], &MagicSquareForceField[9], 0 );
        break;
    }
    if ( gp2 )
    {
        gp2->distSW = 0;
    }
    if ( gp )
    {
        gp->distSW = 0;
    }
    if ( gp2 )
    {
        sceVu0CopyVector( gp2->pos, POS );
    }
    if ( gp )
    {
        sceVu0CopyVector( gp->pos, POS );
    }
    if ( gp2 )
    {
        startParticleGenerator( gp2 );
    }
    if ( gp )
    {
        startParticleGenerator( gp );
    }
    ccBossEffLightCreate( pos, Mode, time, delay );
    return -1;
}
#endif

/*
================
ccBossEffExplodeCreate
================
*/
int ccBossEffExplodeCreate( float *pos )
{
    return ccBossEffEntry( new ccBossEffExplode( pos ) );
}

/*
================
ccBossEffNeedleCreate
================
*/
int ccBossEffNeedleCreate( float *p, float l, float v, float a, int n, short t1, short t2, short t3 )
{
    return ccBossEffEntry( new ccBossEffNeedle( p, l, v, a, n, t1, t2, t3 ) );
}

/*
================
ccBossEffMeteoSwormCreate
================
*/
int ccBossEffMeteoSwormCreate( float *sp, float *ep, int n, float radius, float v, float (*syncPos)[4] )
{
    return ccBossEffEntry( new ccBossEffMeteoSworm( sp, ep, n, radius, v, syncPos ) );
}

/*
================
ccBossEffIceBreakCreate
================
*/
int ccBossEffIceBreakCreate( float *tpos, float scale )
{
    return ccBossEffEntry( new ccBossEffIceBreak( tpos, scale ) );
}

/*
================
ccBossEffThunderStormCreate
================
*/
#ifdef NON_MATCHING // 00479300 ccBossEffThunderStormCreate__FPffi
int ccBossEffThunderStormCreate( float *pos, float radius, int n )
{
    ccSeOnNote( 41, 67 );
    return ccBossEffEntry( new ccBossEffThunderStorm( pos, radius, n ) );
}
#endif

/*
================
ccBossEffLightCreate
================
*/
int ccBossEffLightCreate( float *vec, int mode, int time, int delay )
{
    return ccBossEffEntry( new ccBossEffLight( vec, mode, time, delay ) );
}

// invented: retail has no out-of-line copy; the Create function inlines it
inline ccBossEffMagicalBall::ccBossEffMagicalBall( float ran, float *pos, ccBossBlur *blur, int (*cbFunc)(float *, int) )
{
    m_bEnabled = 1;
    InitData( ran, pos, blur, cbFunc );
}

/*
================
ccBossEffMagicalBallCreate
================
*/
#ifdef NON_MATCHING // 004794b0 ccBossEffMagicalBallCreate__FfPfP10ccBossBlurPFPfi_i OPEN: 68 of 71 words, register/schedule: the inlined constructor's this lives in a stack slot in retail, in a register here
int ccBossEffMagicalBallCreate( float ren, float *pos, ccBossBlur *blur, int (*cbFunc)(float *, int) )
{
    return ccBossEffEntry( new ccBossEffMagicalBall( ren, pos, blur, cbFunc ) );
}
#endif

// invented: retail has no out-of-line copy; the Create function inlines it
inline ccBossEffDead::ccBossEffDead( float *pos, float *ran, int time )
{
    sceVu0CopyVector( Pos, pos );
    if ( ran )
    {
        sceVu0CopyVector( Ran, ran );
    }
    Time = (float)time;
    EffStep = 1;
    EffCount = 0;
    m_bEnabled = 1;
}

/*
================
ccBossEffDeadCreate
================
*/
#ifdef NON_MATCHING // 004795d0 ccBossEffDeadCreate__FPfPfi
int ccBossEffDeadCreate( float *pos, float *ran, int time )
{
    return ccBossEffEntry( new ccBossEffDead( pos, ran, time ) );
}
#endif

/*
================
ccBossEffRockTowerCreate
================
*/
int ccBossEffRockTowerCreate( float *pos, int num )
{
    return ccBossEffEntry( new ccBossEffRockTower( pos, num ) );
}

/*
================
ccBossEffForceGeneratorCreate
================
*/
int ccBossEffForceGeneratorCreate( float *pos, float *dirc, float velocity, float genR, float outR, int num, int life, int type )
{
    return ccBossEffEntry( new ccBossEffBrightMagicSquare( pos, dirc, velocity, genR, outR, num, life, type ) );
}

// invented: retail has no out-of-line copy; the Create function inlines it
inline ccBossEffAutoSamonRing::ccBossEffAutoSamonRing( float *pos, float *dirc, float *param, int type )
{
    float s[4];

    s[0] = s[1] = s[2] = param[0];
    s[3] = 1.0f;
    m_ring = new ccEffSamonRing( pos, dirc, s, type );
    m_ring->SetEnemy( 1 );
    m_scale = param[0];
    m_scaleSpd = param[1];
    m_maxScale = param[2];
    m_bEnabled = 1;
}

/*
================
ccBossEffAutoSamonRingCreate
================
*/
#ifdef NON_MATCHING // 00479900 ccBossEffAutoSamonRingCreate__FPfPfPfi
int ccBossEffAutoSamonRingCreate( float *pos, float *dirc, float *param, int type )
{
    return ccBossEffEntry( new ccBossEffAutoSamonRing( pos, dirc, param, type ) );
}
#endif

// invented: retail has no out-of-line copy; the Create function inlines it
inline ccBossEffFinalPhotonFlash::ccBossEffFinalPhotonFlash( float *pos )
{
    ccStream *ccsc;

    ccsc = ccStream::GetCCSAdrs( "particle" );
    m_scale = 1000.0f;
    m_corona = new ccEff( (ccEffChunk *)ccsc->GetChunkAdrsF( "EFF_x000", 0 ), 1 );
    m_corona->tex.clutChunk = (ccClutChunk *)ccsc->GetChunkAdrsF( "CLT_x000c5", 0 );
    sceVu0CopyVector( m_pos, pos );
    m_actProccess = 0;
    m_actCount = 0;
    m_expSE = 0;
    m_flashSE = 0;
    m_bEnabled = 1;
}

/*
================
ccBossEffFinalPhotonFlashCreate
================
*/
#ifdef NON_MATCHING // 00479a90 ccBossEffFinalPhotonFlashCreate__FPf
int ccBossEffFinalPhotonFlashCreate( float *pos )
{
    return ccBossEffEntry( new ccBossEffFinalPhotonFlash( pos ) );
}
#endif

/*
================
ccBossEffSpikeRainCreate
================
*/
int ccBossEffSpikeRainCreate( ccChar *ch, ccChar *master, void (*funcCB)(ccChar *, float *, int) )
{
    return ccBossEffEntry( new ccBossEffSpikeRain( ch, master, funcCB ) );
}

/*
================
ccBossEffLaserShotCreate
================
*/
int ccBossEffLaserShotCreate( float *sp, float *ep, float v )
{
    return ccBossEffEntry( new ccBossEffLaserShot( sp, ep, v ) );
}

// invented: retail has no out-of-line copy; the Create function inlines it
inline ccBossEffLightBallShock::ccBossEffLightBallShock( float *vp )
{
    ccStream *ccsc;
    float zero[4];
    float param[3];

    ccsc = ccStream::GetCCSAdrs( "xeffect" );
    m_dome = new ccClump( (ccClumpChunk *)ccsc->GetChunkAdrsF( "CMP_ex31exp1", 0 ) );
    m_transparency = 1.0f;
    m_actCount = 0;
    m_scale = 0.0f;
    sceVu0CopyVector( m_pos, vp );
    ccVu0ClearVector( zero );
    param[0] = 0.0f;
    param[1] = 0.6666667f;
    param[2] = 10.0f;
    ccBossEffAutoSamonRingCreate( vp, zero, param, 180 );
    m_bEnabled = 1;
}

/*
================
ccBossEffLightBallShockCreate
================
*/
#ifdef NON_MATCHING // 00479dc0 ccBossEffLightBallShockCreate__FPf
int ccBossEffLightBallShockCreate( float *pos )
{
    return ccBossEffEntry( new ccBossEffLightBallShock( pos ) );
}
#endif

/*
================
ccBossEffStarDustFlashCreate
================
*/
int ccBossEffStarDustFlashCreate( float *pos, float *targetPos )
{
    return ccBossEffEntry( new ccBossEffStarDustFlash( pos, targetPos ) );
}

/*
================
ccBossEffThunder3Create
================
*/
int ccBossEffThunder3Create( float (*sp)[4], float (*ep)[4], float scale, int life, int sync, int col )
{
    return ccBossEffEntry( new ccBossEffThunder3( sp, ep, scale, life, sync, col ) );
}

/*
================
ccBossEffPollenCreate
================
*/
#ifdef NON_MATCHING // 0047a260 ccBossEffPollenCreate__FPf
int ccBossEffPollenCreate( float *pos )
{
    ccParticleForceFieldParam *ff;
    ccParticleGeneratorParam *pp;
    ccParticleGenerator *gp;

    ff = g_pollenFF;
    pp = g_pollenGenerator;
    gp = new ccParticleGenerator( pp, ff++, ff, 0, 0 );
    sceVu0CopyVector( gp->pos, pos );
    gp->pTexMod = 110;
    startParticleGenerator( gp );
    return -1;
}
#endif

/*
================
ccBossEffEnergyGrowCreate
================
*/
int ccBossEffEnergyGrowCreate( float *pos, float *gp, float *vp, float *rp, float *fp, int life, int type )
{
    return ccBossEffEntry( new ccBossEffEnergyGrow( pos, gp, vp, rp, fp, life, type ) );
}

/*
================
ccBossEffExplode2Create
================
*/
#ifdef NON_MATCHING // 0047a420 ccBossEffExplode2Create__FPf
int ccBossEffExplode2Create( float *pos )
{
    ccParticleGenerator *gp5;
    ccParticleGenerator *gp4;
    ccParticleGenerator *gp3;
    ccParticleGenerator *gp2;
    ccParticleGenerator *gp;
    float offset[4];

    sceVu0CopyVector( offset, pos );
    gp = new ccParticleGenerator( &BurstSmokeGenerator[2], &BurstSmokeForceField[2], 0, 0, 0 );
    offset[2] += 100.0f;
    sceVu0CopyVector( gp->pos, offset );
    startParticleGenerator( gp );
    gp2 = new ccParticleGenerator( &BurstSmokeGenerator[2], &BurstSmokeForceField[2], 0, 0, 0 );
    offset[2] += 70.0f;
    sceVu0CopyVector( gp2->pos, offset );
    startParticleGenerator( gp2 );
    gp3 = new ccParticleGenerator( &BurstSmokeGenerator[3], &BurstSmokeForceField[2], 0, 0, 0 );
    sceVu0CopyVector( gp3->pos, offset );
    startParticleGenerator( gp3 );
    gp4 = new ccParticleGenerator( &BurstSmokeGenerator[4], &BurstSmokeForceField[3], &BurstSmokeForceField[2], 0, 0 );
    offset[2] = 0.0f;
    sceVu0CopyVector( gp4->pos, offset );
    startParticleGenerator( gp4 );
    gp5 = new ccParticleGenerator( &BurstSmokeGenerator[7], &BurstSmokeForceField[6], &BurstSmokeForceField[7], &BurstSmokeForceField[8], 0 );
    offset[2] += 90.0f;
    sceVu0CopyVector( gp5->pos, offset );
    startParticleGenerator( gp5 );
    ccEnemyEffDust( pos, 10, 5.0f );
    return -1;
}
#endif

/*
================
ccBossEffRefrectionLaserCreate
================
*/
int ccBossEffRefrectionLaserCreate( float *sp, float *ep, ccChar * *tp, int tpNum, void (*func)(ccChar *) )
{
    return ccBossEffEntry( new ccBossEffRefrectionLaser( sp, ep, tp, tpNum, func ) );
}

/*
================
ccBossEffTransEffectCreate
================
*/
#ifdef NON_MATCHING // 0047a7a0 ccBossEffTransEffectCreate__FPf
int ccBossEffTransEffectCreate( float *pos )
{
    ccParticleGenerator *gp2;
    ccParticleGenerator *gp;

    gp = new ccParticleGenerator( g_transEffGen, g_transEffFF, 0, 0, 0 );
    if ( gp )
    {
        sceVu0CopyVector( gp->pos, pos );
        startParticleGenerator( gp );
    }
    gp2 = new ccParticleGenerator( &MagicSquareGenerator[6], &MagicSquareForceField[8], &MagicSquareForceField[7], 0, 0 );
    gp = new ccParticleGenerator( &MagicSquareGenerator[5], &MagicSquareForceField[6], &MagicSquareForceField[10], &MagicSquareForceField[9], 0 );
    if ( gp )
    {
        sceVu0CopyVector( gp->pos, pos );
        gp->pTexMod = 114;
        startParticleGenerator( gp );
    }
    if ( gp2 )
    {
        sceVu0CopyVector( gp2->pos, pos );
        gp2->pTexMod = 31;
        startParticleGenerator( gp2 );
    }
    return -1;
}
#endif

/*
================
ccBossEffPhantomCreate
================
*/
int ccBossEffPhantomCreate( float *pos, float dirc )
{
    return ccBossEffEntry( new ccBossEffPhantom( pos, dirc ) );
}

// invented: retail has no out-of-line copy; the Create function inlines it
inline ccBossEffWave::ccBossEffWave( float *pos, void (*func)(ccAnm *, float *) )
{
    ccStream *ccsc;

    ccsc = ccStream::GetCCSAdrs( "xeffect" );
    m_anmWave = new ccAnm;
    m_anmWave->SetAnm( ccsc, "ANM_xx11wave", 0 );
    m_anmWave->frameSpd = 512;
    sceVu0CopyVector( m_pos, pos );
    m_func = func;
    m_bEnabled = 1;
}

/*
================
ccBossEffWaveCreate
================
*/
#ifdef NON_MATCHING // 0047a9f0 ccBossEffWaveCreate__FPfPFP5ccAnmPf_v
int ccBossEffWaveCreate( float *pos, void (*func)(ccAnm *, float *) )
{
    ccBossEffWave *n;

    n = new ccBossEffWave( pos, func );
    return ccBossEffEntry( n );
}
#endif

// invented: retail has no out-of-line copy; the Create function inlines it
inline ccBossEffFlush::ccBossEffFlush( float ss, float es, float *pos )
{
    ccStream *ccsc;

    ccsc = ccStream::GetCCSAdrs( "particle" );
    m_corona = new ccEff( (ccEffChunk *)ccsc->GetChunkAdrsF( "EFF_x000", 0 ), 1 );
    m_corona->tex.clutChunk = (ccClutChunk *)ccsc->GetChunkAdrsF( "CLT_x000c5", 0 );
    sceVu0CopyVector( m_pos, pos );
    m_ss = ss;
    m_es = es;
    m_scale = ss;
    m_bEnabled = 1;
}

/*
================
ccBossEffFlushCreate
================
*/
#ifdef NON_MATCHING // 0047ab70 ccBossEffFlushCreate__FPfff
int ccBossEffFlushCreate( float *pos, float ss, float es )
{
    return ccBossEffEntry( new ccBossEffFlush( ss, es, pos ) );
}
#endif

/*
================
ccBossEffLaserRainCreate2
================
*/
ccIBossEff *ccBossEffLaserRainCreate2( float *tpos, float range, float (*posTbl)[4], int tblNum )
{
    ccBossEffLaserRain2 *eff;

    eff = new ccBossEffLaserRain2( tpos, range, posTbl, tblNum );
    ccBossEffEntry( eff );
    return eff;
}

/*
================
ccBossEffTeraLaserCreate
================
*/
ccIBossEff *ccBossEffTeraLaserCreate( float *pos, float *dirc, float *scale, float *tpos, int (*func)(float *) )
{
    ccIBossEff *eff;

    eff = new ccBossEffTeraLaser( pos, dirc, scale, tpos, func );
    ccBossEffEntry( eff );
    return eff;
}

// retail expands the constructor in ccBossEffRootDrainCreate
inline ccBossEffDrain::ccBossEffDrain( float *pos )
{
    sceVu0CopyVector( m_pos, pos );
    m_time = 0.0f;
    m_gp = 0;
    m_proccess = 1;
    m_count = 0;
    m_bEnabled = 1;
}

/*
================
ccBossEffRootDrainCreate
================
*/
ccIBossEff *ccBossEffRootDrainCreate( float *pos )
{
    ccIBossEff *eff;

    eff = new ccBossEffDrain( pos );
    if ( ccBossEffEntry( eff ) < 0 )
    {
        if ( eff )
        {
            delete eff;
        }
        eff = 0;
    }
    return eff;
}

/*
================
ccBossEffTransformCreate
================
*/
ccIBossEff *ccBossEffTransformCreate( float *pos )
{
    ccIBossEff *eff;

    eff = new ccBossEffTransform( pos );
    ccBossEffEntry( eff );
    return eff;
}

/*
================
ccBossEffGenerateEyeCreate
================
*/
void ccBossEffGenerateEyeCreate( float *pos )
{
    ccParticleGeneratorParam *gen;
    ccParticleForceFieldParam *ff;
    ccParticleGenerator *gp;

    gen = g_generateEyeGen;
    ff = g_generateEyeFF;
    gp = new ccParticleGenerator( gen, ff, 0, 0, 0 );
    if ( gp )
    {
        sceVu0CopyVector( gp->pos, pos );
        startParticleGenerator( gp );
    }
}


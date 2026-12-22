// effect2.cpp -- skill effect elements: the animated objects the skills and summons are built from

#include "source/effect2.h"
#include "source/particle.h"
#include "source/boss.h"
#include "source/bosseff.h"
#include "source/common.h"
#include "source/camera.h"
#include "source/menu.h"
#include "source/menuwin.h"
#include "source/effect.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/evmng.h"
#include "source/entctrl.h"
#include "source/efftblB.h"
#include "system/libccs2.h"
#include "source/calc.h"
#include "source/sndlib.h"
#include "source/world_man.h"
#include "system/syslayer.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

// invented name: gives a coordinate a local matrix (retail inlines it, holding the coordinate across the copy)
static inline void ccSetCoordMatrix( ccCoord *coord, float ( *mat )[4] )
{
    sceVu0CopyMatrix( coord->matrix, mat );
    coord->matCalcSW = 1;
}

// invented name: places a particle generator (retail inlines it, working out the position argument before it
// reads the generator)
static inline void ccSetGeneratorPos( ccParticleGenerator *gp, float *pos )
{
    sceVu0CopyVector( gp->pos, pos );
}

// invented name: the point at time t of the cubic Bezier curve p0..p3, each taken to screen space first
static inline void ccBezierPoint( float *out, float *p0, float *p1, float *p2, float *p3, float t )
{
    float b[4];
    float m[4][4];
    float T;
    float T2;
    float t2;

    T = 1.0f - t;
    T2 = T * T;
    t2 = t * t;
    b[0] = T2 * T;
    b[1] = 3.0f * T2 * t;
    b[2] = 3.0f * T * t2;
    b[3] = t * t2;
    ccTransPosW2P( m[0], p0 );
    ccTransPosW2P( m[1], p1 );
    ccTransPosW2P( m[2], p2 );
    ccTransPosW2P( m[3], p3 );
    sceVu0ApplyMatrix( out, m, b );
}

// invented name: the point at time t of the cubic Bezier curve p0..p3, points already in screen space
static inline void ccBezierPointP( float *out, float *p0, float *p1, float *p2, float *p3, float t )
{
    float b[4];
    float m[4][4];
    float T;
    float T2;
    float t2;

    T = 1.0f - t;
    T2 = T * T;
    t2 = t * t;
    b[0] = T2 * T;
    b[1] = 3.0f * T2 * t;
    b[2] = 3.0f * T * t2;
    b[3] = t * t2;
    sceVu0CopyVector( m[0], p0 );
    sceVu0CopyVector( m[1], p1 );
    sceVu0CopyVector( m[2], p2 );
    sceVu0CopyVector( m[3], p3 );
    sceVu0ApplyMatrix( out, m, b );
    out[3] = 1.0f;
}

// invented name: the ground on the line from a position to `height` along the z axis of P space, or the
// position itself where there is none (retail's
// temporaries are not in the debug info's locals)
static inline void ccGetGroundPos( float *out, float *pos, float height )
{
    float a[4];
    float b[4];
    float d;

    ccTransPosW2P( a, pos );
    b[2] = a[2] + height;
    d = ccHitCheckLM2( a, b, 0x20000000 );
    if ( d != -1.0f )
    {
        ccTransPosP2W( out, b );
    }
    if ( d == -1.0f )
    {
        sceVu0CopyVector( out, pos );
    }
}

// invented name: an object of an animation, by name (retail evaluates the name before the ccAnm)
static inline ccObj *ccGetAnmObj( ccAnm *anm, char const *name )
{
    return (ccObj *)anm->GetSubstAdrsF( name, 0 );
}

// invented name: the skill's damage on its target position (retail inlines it)
static inline void ccSkillElementDamage( ccSkill *skill )
{
    int ID = skill->ID;

    ccSkillDamage2( skill->creator, skill->target, skill->tPos, skill->tType, skill->acFlag, ID );
}

// invented name: the skill's damage by an attacker on its target position, when it has no target character
// (retail inlines it: the tornado's levels)
static inline void ccSkillPosDamage( ccChar *attacker, ccSkill *skill )
{
    int ID = skill->ID;

    ccSkillDamage( attacker, skill->tPos, skill->tType, ID );
}

// invented name: the tornado's smoke in the element of a skill's parameters (retail inlines it in the
// tornado's fourth level)
static inline void ccSkillTornadeSmoke( float *tpos, float *offset, ccSkillParam *param, int level )
{
    effSkillTornadeSmoke( tpos, offset, param->type & 0xfc, level );
}

// invented name: switches an object's fog (retail inlines it, with the switch as its parameter)
static inline void ccSetObjFogSw( ccObj *obj, int sw )
{
    obj->fogSW = sw;
}

static ccParticleGeneratorParam effElementGeneratorTbl[13] = {
    { 0, 2, 1, 0, 0, 1, 1, 30, 10.0f, 25, 44, 0, 0, 10.0f, 30.0f, 0.4f, 0.0f, 0.0f, 0, 0, 256, 256, { -1, -1, -1, -1 } },
    { 0, 2, 1, 1, 0, 1, 0, -1, 70.0f, 10, 114, 0, 0, 6.0f, 5.0f, 0.2f, 0.0f, 0.0f, 0, 0, 4352, 80, { -1, -1, -1, -1 } },
    { 0, 2, 1, 0, 0, 1, 0, 30, 200.0f, 50, 158, 0, 32767, 25.0f, 50.0f, 0.3f, 0.0f, 0.0f, 0, 0, 256, 256, { -1, -1, -1, -1 } },
    { 0, 2, 1, 1, 1, 0, 0, -1, 200.0f, 15, 156, 0, 0, 0.0f, 10.0f, 0.0f, 0.5f, 0.0f, 0, 0, 512, 64, { -1, -1, -1, -1 } },
    { 0, 2, 2, 0, 0, 0, 0, -1, 300.0f, 35, 109, 0, 0, 10.0f, 100.0f, 0.3f, 0.0f, 0.0f, 0, 0, 256, 1024, { -1, -1, -1, -1 } },
    { 0, 2, 2, 0, 0, 0, 0, -1, 100.0f, 15, 123, 0, 0, 10.0f, 100.0f, 0.3f, 0.0f, 0.0f, 0, 0, 256, 1024, { -1, -1, -1, -1 } },
    { 0, 0, 2, 1, 0, 0, 0, -1, 50.0f, 20, 31, 0, 0, 3.0f, 60.0f, 0.1f, 0.0f, 0.0f, 0, 0, 256, 256, { -1, -1, -1, -1 } },
    { 0, 1, 0, 0, 0, 0, 0, -1, 500.0f, 90, 91, 0, -16384, 10.0f, 10.0f, 1.0f, 0.5f, 0.5f, 0, 0, 512, 192, { -1, -1, -1, -1 } },
    { 1, 1, 0, 1, 0, 1, 7, -1, 200.0f, 30, 2, 0, 0, 0.0f, 100.0f, 1.0f, 0.5f, 0.0f, 0, 0, 256, 2048, { -1, -1, -1, -1 } },
    { 0, 0, 2, 1, 0, 0, 0, -1, 50.0f, 20, 31, 0, 0, 3.0f, 30.0f, 0.1f, 0.0f, 0.0f, 0, 0, 256, 256, { -1, -1, -1, -1 } },
    { 0, 1, 1, 1, 1, 0, 0, 40, 100.0f, 25, 115, 0, 0, 30.0f, 60.0f, 0.3f, 0.0f, 0.0f, 0, 0, 256, 256, { -1, -1, -1, -1 } },
    { 0, 2, 1, 0, 0, 0, 0, 1, 300.0f, 35, 141, 0, 0, 10.0f, 100.0f, 0.3f, 0.0f, 0.0f, 0, 0, 256, 1024, { -1, -1, -1, -1 } },
    { 0, 0, 2, 1, 0, 0, 0, -1, 50.0f, 20, 31, 0, 0, 3.0f, 60.0f, 0.1f, 0.0f, 0.0f, 0, 0, 256, 256, { -1, -1, -1, -1 } },
};

static ccParticleForceFieldParam effElementFFTbl[22] = {
    { 0, 0, 6, 0, 0.0f, { 1.4f, 15.0f, 30.0f, 1.0f } },
    { 0, 0, 1, 0, 0.0f, { 0.0f, 0.0f, -0.5f, 1.0f } },
    { 0, 0, 1, 0, 0.0f, { 0.0f, 0.0f, -0.5f, 1.0f } },
    { 0, 0, 1, 0, 0.0f, { 0.0f, 0.0f, 0.4f, 1.0f } },
    { 0, 0, 2, 240, 0.0f, { 0.0f, 0.0f, 0.01f, 1.0f } },
    { 0, 0, 6, 0, 0.0f, { 2.0f, 2.0f, 5.0f, 1.0f } },
    { 0, 0, 6, 0, 0.0f, { 1.4f, 8.0f, 30.0f, 1.0f } },
    { 0, 0, 6, 0, 0.0f, { 3.0f, 1.5f, 10.0f, 1.0f } },
    { 0, 0, 6, 0, 0.0f, { 7.5f, 3.0f, 6.0f, 1.0f } },
    { 0, 0, 2, 0, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 0, 0, 6, 0, 0.0f, { 1.4f, 25.0f, 60.0f, 1.0f } },
    { 0, 0, 6, 0, 0.0f, { 1.0f, 5.0f, 15.0f, 1.0f } },
    { 1, 3, 1, 0, 0.0f, { 0.2f, 0.0f, 0.0f, 1.0f } },
    { 1, 0, 6, 0, 0.0f, { 20.0f, 0.2f, 30.0f, 1.0f } },
    { 0, 0, 6, 0, 0.0f, { 8.0f, 1.5f, 15.0f, 1.0f } },
    { 0, 0, 2, 1024, 0.0f, { 0.0f, 0.0f, 0.0f, 1.0f } },
    { 0, 0, 6, 0, 0.0f, { 1.0f, 6.0f, 1.0f, 1.0f } },
    { 0, 0, 6, 0, 0.0f, { 4.0f, 0.0f, 15.0f, 1.0f } },
    { 0, 0, 6, 0, 0.0f, { 1.4f, 15.0f, 60.0f, 1.0f } },
    { 0, 0, 1, 0, 0.0f, { 0.0f, 0.0f, -0.6f, 1.0f } },
    { 1, 0, 6, 0, 0.0f, { 10.0f, 0.1f, 50.0f, 1.0f } },
    { 0, 0, 1, 0, 0.0f, { 0.0f, 0.0f, 1.0f, 1.0f } },
};

/*
================
ccElementShock
================
*/
static void ccElementShock( float *_pos, int attr )
{
    float dirc[4];
    int ringTex;
    float pos[4];
    float offset[4];
    float mat[4][4];

    ccVu0ClearVector( dirc );
    switch ( attr & 0xfc )
    {
    case 0x10:
        ringTex = 191;
        break;
    case 8:
        ringTex = 190;
        break;
    case 0x40:
        ringTex = 192;
        break;
    case 4:
        ringTex = 196;
        break;
    case 0x20:
        ringTex = 193;
        break;
    case 0x80:
        ringTex = 194;
        break;
    default:
        ringTex = -1;
        break;
    }
    if ( ringTex != -1 )
    {
        dirc[1] = ccRandF( PI );
        dirc[2] = ccRandF( PI );
        ccVu0ClearVector( offset );
        offset[0] = 100.0f + ccRandF( 300.0f );
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixY( mat, mat, fabs( ccRandF( PI ) ) );
        sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
        sceVu0ApplyMatrix( offset, mat, offset );
        ccTransPosW2P( pos, _pos );
        sceVu0AddVector( pos, _pos, offset );
        ccTransPosP2W( pos, pos );
        effSummonRingElement( pos, dirc, ringTex );
    }
}

/*
================
ccEffectElementManager::ccEffectElementManager
================
*/
ccEffectElementManager::ccEffectElementManager()
{
    int i;

    for ( i = 0; i < 1024; i++ )
    {
        m_effTbl[i] = 0;
    }
}

/*
================
ccEffectElementManager::~ccEffectElementManager
================
*/
ccEffectElementManager::~ccEffectElementManager()
{
    ccEffectElement **eff;
    int i;

    eff = m_effTbl;
    for ( i = 0; i < 1024; i++ )
    {
        if ( *eff )
        {
            delete *eff;
        }
        eff++;
    }
}

/*
================
ccEffectElementManager::Main
================
*/
void ccEffectElementManager::Main()
{
    int m;
    ccEffectElement **tbl;
    ccEffectElement *eff;

    m = 256;
    tbl = m_effTbl;
    worldman->SetActiveLayer( 3 );
    // the table is walked four slots at a time
    while ( m-- )
    {
        eff = tbl[0];
        if ( eff )
        {
            if ( eff->m_delFlag )
            {
                delete eff;
                tbl[0] = 0;
            }
            else
            {
                eff->Main();
            }
        }
        eff = tbl[1];
        if ( eff )
        {
            if ( eff->m_delFlag )
            {
                delete eff;
                tbl[1] = 0;
            }
            else
            {
                eff->Main();
            }
        }
        eff = tbl[2];
        if ( eff )
        {
            if ( eff->m_delFlag )
            {
                delete eff;
                tbl[2] = 0;
            }
            else
            {
                eff->Main();
            }
        }
        eff = tbl[3];
        if ( eff )
        {
            if ( eff->m_delFlag )
            {
                delete eff;
                tbl[3] = 0;
            }
            else
            {
                eff->Main();
            }
        }
        tbl += 4;
    }
    worldman->SetActiveLayer( 0 );
}

/*
================
ccAnimateObject::SetFade
================
*/
void ccAnimateObject::SetFade( float st, float et, float time )
{
    if ( time <= 0.0f )
    {
        m_transparency = et;
    }
    else
    {
        m_startFade = st;
        m_endFade = et;
        m_fadeSpd = ( et - st ) / time;
        m_transparency = st;
        m_fadeFlag = 1;
    }
}

/*
================
ccAnimateObject::AnimateFade
================
*/
int ccAnimateObject::AnimateFade()
{
    if ( m_fadeFlag )
    {
        m_transparency += m_fadeSpd;
        if ( m_endFade < m_startFade )
        {
            if ( m_transparency < m_endFade )
            {
                m_transparency = m_endFade;
                m_fadeFlag = 0;
                return 1;
            }
        }
        else if ( m_transparency > m_endFade )
        {
            m_transparency = m_endFade;
            m_fadeFlag = 0;
            return 1;
        }
        m_fadeSpd += m_fadeAccel;
        return 0;
    }
    return 1;
}

/*
================
ccAnimateObject::SetScaleAnm
================
*/
void ccAnimateObject::SetScaleAnm( float ss, float es, float time )
{
    float vs[4];
    float ve[4];

    vs[0] = vs[1] = vs[2] = ss;
    vs[3] = 1.0f;
    ve[0] = ve[1] = ve[2] = es;
    ve[3] = 1.0f;
    SetScaleAnm( vs, ve, time );
}

/*
================
ccAnimateObject::SetScaleAnm
================
*/
void ccAnimateObject::SetScaleAnm( float *ss, float *es, float time )
{
    int i;

    if ( time <= 0.0f )
    {
        sceVu0CopyVector( m_scale, es );
    }
    else
    {
        sceVu0CopyVector( m_startScale, ss );
        sceVu0CopyVector( m_endScale, es );
        for ( i = 0; i < 3; i++ )
        {
            m_scaleSpd[i] = ( es[i] - ss[i] ) / time;
        }
        sceVu0CopyVector( m_scale, ss );
        m_scaleFlag = 1;
        ccVu0ClearVector( m_scaleAccel );
    }
}

/*
================
ccAnimateObject::AnimateScale
================
*/
int ccAnimateObject::AnimateScale()
{
    int allEnd;
    float s[4];
    float *ss;
    float *es;
    int i;

    allEnd = 1;
    if ( m_scaleFlag )
    {
        ss = m_startScale;
        es = m_endScale;
        sceVu0CopyVector( s, m_scale );
        sceVu0AddVector( s, s, m_scaleSpd );
        for ( i = 0; i < 3; i++ )
        {
            if ( ss[i] < es[i] )
            {
                if ( s[i] >= es[i] )
                {
                    s[i] = es[i];
                }
                else
                {
                    allEnd = 0;
                }
            }
            else if ( s[i] <= es[i] )
            {
                s[i] = es[i];
            }
            else
            {
                allEnd = 0;
            }
        }
        if ( allEnd )
        {
            m_scaleFlag = 0;
        }
        sceVu0CopyVector( m_scale, s );
        sceVu0AddVector( m_scaleSpd, m_scaleSpd, m_scaleAccel );
        return 0;
    }
    return allEnd;
}

/*
================
ccAnimateObject::AnimateSpeed
================
*/
int ccAnimateObject::AnimateSpeed()
{
    int i;
    float sv[4];
    float ev[4];
    float v[4];
    int allEnd;

    allEnd = 1;
    if ( m_accelFlag )
    {
        sceVu0AddVector( m_speed, m_speed, m_accel );
        sceVu0CopyVector( sv, m_startSpeed );
        sceVu0CopyVector( ev, m_endSpeed );
        sceVu0CopyVector( v, m_speed );
        for ( i = 0; i < 3; i++ )
        {
            if ( sv[i] < ev[i] )
            {
                if ( v[i] >= ev[i] )
                {
                    v[i] = ev[i];
                }
                else
                {
                    allEnd = 0;
                }
            }
            else if ( v[i] <= ev[i] )
            {
                v[i] = ev[i];
            }
            else
            {
                allEnd = 0;
            }
        }
        sceVu0CopyVector( m_speed, v );
        if ( allEnd )
        {
            m_accelFlag = 0;
            return 1;
        }
    }
    return 0;
}

/*
================
ccAnimateObject::AnimatePos
================
*/
int ccAnimateObject::AnimatePos()
{
    int i;
    float spP[4];
    float epP[4];
    float posP[4];
    int allEnd;

    allEnd = 1;
    if ( m_posFlag )
    {
        ccTransPosW2P( spP, m_sp );
        ccTransPosW2P( epP, m_ep );
        ccTransPosW2P( posP, m_pos );
        sceVu0AddVector( posP, posP, m_speed );
        for ( i = 0; i < 3; i++ )
        {
            if ( spP[i] < epP[i] )
            {
                if ( posP[i] >= epP[i] )
                {
                    posP[i] = epP[i];
                }
                else
                {
                    allEnd = 0;
                }
            }
            else if ( posP[i] <= epP[i] )
            {
                posP[i] = epP[i];
            }
            else
            {
                allEnd = 0;
            }
        }
        ccTransPosP2W( m_pos, posP );
        if ( allEnd )
        {
            m_posFlag = 0;
            return 1;
        }
    }
    AnimateSpeed();
    return 0;
}

/*
================
ccFallElement::ccFallElement
================
*/
#ifdef NON_MATCHING // 004e9610 __ct__13ccFallElementFP7ccSkillii OPEN: 4 of 707 words, schedule: at the start of case 3 retail loads this before zeroing rad
ccFallElement::ccFallElement( ccSkill *skillPtr, int atr, int level )
{
    float tpos[4];
    float tposP[4];
    int levelCount[4] = { 1, 4, 8, 15 };
    ELEMENT_T *elements;

    m_skillPtr = skillPtr;
    m_attr = atr;
    m_level = level;
    m_target = skillPtr->target;
    m_elmNum = levelCount[level - 1];
    m_elements = new ELEMENT_T[m_elmNum];
    elements = m_elements;
    m_iceShockSEOne = 0;
    sceVu0CopyVector( tpos, skillPtr->tPos );
    ccTransPosW2P( tposP, tpos );
    sceVu0CopyVector( m_pos, tpos );
    switch ( atr )
    {
    case 0x10:
    {
        int i;

        for ( i = 0; i < m_elmNum; i++ )
        {
            m_elements[i].elm = new ccFireElement;
            m_elements[i].elm->SetScale( 1.5f );
        }
        break;
    }
    case 4:
    {
        int i;

        for ( i = 0; i < m_elmNum; i++ )
        {
            m_elements[i].elm = new ccRockElement;
            m_elements[i].elm->SetScale( 1.5f );
        }
        break;
    }
    case 0x80:
    {
        float st[4] = { 1.0f, 1.0f, 4.0f, 8.0f };
        int i;

        for ( i = 0; i < m_elmNum; i++ )
        {
            m_elements[i].elm = new ccDarkElement;
            m_elements[i].elm->SetScale( st[m_level - 1] );
        }
        break;
    }
    case 8:
    {
        float st[4] = { 1.0f, 1.0f, 3.0f, 4.0f };
        int i;

        for ( i = 0; i < m_elmNum; i++ )
        {
            m_elements[i].elm = new ccIceElement( abs( ccRand() & 3 ) + 4 );
            m_elements[i].elm->SetScale( 4.0f );
        }
        break;
    }
    default:
        ccASSERT( 0 );
        break;
    }
    switch ( level )
    {
    case 2:
    {
        float sp[4];
        float spP[4];
        float offset[4];
        float tpos[4];
        float tposP[4];
        float mat[4][4];
        float rad;
        int i;

        rad = 0.0f;
        sceVu0CopyVector( tpos, m_skillPtr->tPos );
        ccTransPosW2P( tposP, tpos );
        SPIRAL_RADIUS = 500.0f;
        SPIRAL_HEIGHT = 680.0f;
        m_hitCheck = 1;
        m_velocity = 10.0f;
        for ( i = 0; i < m_elmNum; i++ )
        {
            ccVu0ClearVector( offset );
            offset[0] = SPIRAL_RADIUS;
            offset[2] = SPIRAL_HEIGHT;
            sceVu0UnitMatrix( mat );
            sceVu0RotMatrixZ( mat, mat, rad );
            sceVu0ApplyMatrix( offset, mat, offset );
            sceVu0AddVector( spP, tposP, offset );
            ccTransPosW2P( sp, spP );
            sceVu0CopyVector( elements[i].elm->m_sp, sp );
            sceVu0CopyVector( elements[i].elm->m_ep, tpos );
            sceVu0CopyVector( elements[i].elm->m_pos, sp );
            rad += 2.0f * PI / m_elmNum;
            if ( rad >= PI )
            {
                rad -= 2.0f * PI;
            }
            elements[i].height = tpos[2] + SPIRAL_HEIGHT;
            elements[i].radius = SPIRAL_RADIUS;
            elements[i].rad = rad;
            elements[i].interval = ( i + 1 ) / 2 * 15;
        }
        break;
    }
    case 3:
    case 4:
    {
        float sp[4];
        float ep[4];
        float spP[4];
        float epP[4];
        float offset[4];
        float mat[4][4];
        float drad = 0.0f; // the debug info records it; nothing reads it
        float rad;
        float tan;
        float targetDirc;
        int i;
        float d;

        m_hitCheck = 1;
        m_velocity = 10.0f;
        rad = 0.0f;
        for ( i = 0; i < m_elmNum; i++ )
        {
            sceVu0CopyVector( sp, m_skillPtr->tPos );
            ccTransPosW2P( spP, sp );
            ccVu0ClearVector( offset );
            offset[0] = fabs( ccRandF( 400.0f ) ) + 100.0;
            offset[2] = 680.0f;
            sceVu0UnitMatrix( mat );
            sceVu0RotMatrixZ( mat, mat, rad );
            sceVu0ApplyMatrix( offset, mat, offset );
            sceVu0AddVector( spP, offset, spP );
            ccTransPosP2W( sp, spP );
            sceVu0CopyVector( epP, spP );
            epP[2] += 1000.0f;
            if ( ccHitCheckLM2( spP, epP, 0x20000000 ) == -1.0f )
            {
                d = ccRandF( PI );
                sceVu0CopyVector( epP, spP );
                epP[2] = tposP[2] + ccRandF( 200.0f );
            }
            ccTransPosP2W( ep, epP );
            sceVu0CopyVector( elements[i].elm->m_sp, sp );
            sceVu0CopyVector( elements[i].elm->m_ep, ep );
            sceVu0CopyVector( elements[i].elm->m_pos, sp );
            tan = atan2f( spP[2] - epP[2], ccGetDist( spP, epP ) );
            targetDirc = ccGetDirc( spP, epP );
            sceVu0UnitMatrix( mat );
            ccVu0ClearVector( offset );
            offset[0] = m_velocity;
            sceVu0RotMatrixY( mat, mat, tan );
            sceVu0RotMatrixZ( mat, mat, targetDirc );
            sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
            sceVu0ApplyMatrix( elements[i].elm->m_speed, mat, offset );
            ccVu0ClearVector( offset );
            offset[0] = 10.0f;
            sceVu0ApplyMatrix( elements[i].elm->m_accel, mat, offset );
            elements[i].elm->m_dirc[1] = tan;
            elements[i].elm->m_dirc[2] = targetDirc;
            elements[i].interval = i / 2 * 5;
            rad = ccRandF( PI );
            elements[i].seOn = 0;
        }
        break;
    }
    }
}
#endif

/*
================
ccFallElement::~ccFallElement
================
*/
ccFallElement::~ccFallElement()
{
    int i;

    for ( i = 0; i < m_elmNum; i++ )
    {
        delete m_elements[i].elm;
    }
    delete[] m_elements;
}

/*
================
ccFallElement::Main
================
*/
void ccFallElement::Main()
{
    ELEMENT_T *elements;
    ccDrawElement *drawElm;
    int tblNum;
    int count;
    int attr;
    float posP[4];
    float spP[4];
    float epP[4];
    float sp[4];
    float ep[4];
    float pos[4];
    int allEnd;
    float speed[4];
    float velocity;

    elements = m_elements;
    tblNum = m_elmNum;
    count = m_count++;
    attr = m_attr;
    switch ( m_proccess )
    {
    case 0:
        allEnd = 1;
        for ( ; tblNum--; elements++ )
        {
            drawElm = elements->elm;
            if ( !drawElm->m_delFlag )
            {
                if ( elements->interval-- <= 0 )
                {
                    if ( !elements->seOn )
                    {
                        if ( attr == 0x40 )
                        {
                            ccSeOn3D( 0x29, pos );
                        }
                        else if ( attr != 8 )
                        {
                            ccSeOn3D( 0x39, drawElm->m_pos );
                        }
                        elements->seOn = 1;
                    }
                    sceVu0CopyVector( pos, drawElm->m_pos );
                    sceVu0CopyVector( sp, drawElm->m_sp );
                    sceVu0CopyVector( ep, drawElm->m_ep );
                    ccTransPosW2P( spP, sp );
                    ccTransPosW2P( epP, ep );
                    ccTransPosW2P( posP, pos );
                    sceVu0AddVector( posP, posP, drawElm->m_speed );
                    ccTransPosP2W( drawElm->m_pos, posP );
                    sceVu0CopyVector( pos, drawElm->m_pos );
                    sceVu0AddVector( drawElm->m_speed, drawElm->m_speed, drawElm->m_accel );
                    ccVu0ClearVector( speed );
                    velocity = ccGetDist3D( speed, drawElm->m_speed );
                    if ( velocity > 200.0f )
                    {
                        sceVu0Normalize( speed, drawElm->m_speed );
                        sceVu0ScaleVector( drawElm->m_speed, speed, 200.0f );
                    }
                    drawElm->Main();
                    if ( pos[2] <= ep[2] )
                    {
                        pos[2] = ep[2];
                        drawElm->m_delFlag = 1;
                        Shock( ep );
                    }
                    allEnd = 0;
                }
            }
        }
        {
            int DAMAGE[4] = { 0, 10, 20, 30 };

            if ( m_attr != 8 )
            {
                if ( count == DAMAGE[0] + 5 || count == DAMAGE[1] + 5 || count == DAMAGE[2] + 5 || count == DAMAGE[3] + 5 )
                {
                    if ( ccSkillEntryCheck( m_skillPtr ) )
                    {
                        ccChar *creator;
                        float tPos[4];
                        int tType;
                        int ID;

                        creator = m_skillPtr->creator;
                        sceVu0CopyVector( tPos, m_skillPtr->tPos );
                        tType = m_skillPtr->tType;
                        ID = m_skillPtr->ID;
                        ccSkillDamage2( creator, m_skillPtr->target, tPos, tType, m_skillPtr->acFlag, ID );
                    }
                }
            }
        }
        if ( allEnd )
        {
            m_count = 0;
            m_proccess++;
        }
        break;
    case 1:
        if ( m_count++ == 15 )
        {
            m_delFlag = 1;
        }
        break;
    }
}

/*
================
ccDrawElement::Main
================
*/
void ccDrawElement::Main()
{
    if ( m_life >= 0 )
    {
        if ( m_life-- == 0 )
        {
            m_delFlag = 1;
        }
    }
    Draw();
}

/*
================
ccFallElement::Shock
================
*/
void ccFallElement::Shock( float *pos )
{
    int attr;
    float r[4];
    float spd[4];

    ccVu0ClearVector( r );
    r[0] = DEG2RAD( -16384 );
    r[2] = ccRandF( PI );
    ccVu0ClearVector( spd );
    switch ( m_attr & 0xfc )
    {
    case 0x10:
        attr = 0;
        break;
    case 8:
        attr = 1;
        break;
    case 0x40:
        attr = 2;
        break;
    case 0x20:
        attr = 3;
        break;
    case 0x80:
        attr = 4;
        break;
    case 4:
        attr = 5;
        break;
    }
    effExplode3( pos, spd, 2.0f, attr );
    effRadiateSomething2( pos, r, 20.0f, m_attr & 0xfc, 4 );
    if ( checkCameraShakeRange( pos ) )
    {
        cameraShake( 2, 2, 3, 2 );
    }
    if ( m_attr == 8 )
    {
        ccSeOn3D( 0x41, pos );
        if ( !m_iceShockSEOne )
        {
            ccSeOn3DNote( 0x42, pos, 0x30 );
            m_iceShockSEOne = 1;
        }
    }
    else
    {
        effSkillBreakSE( pos, m_attr );
    }
}

/*
================
ccThunderFallElement::ccThunderFallElement
================
*/
ccThunderFallElement::ccThunderFallElement( ccSkill *skillPtr, int level )
{
    int levelCount[4] = { 1, 2, 3, 8 };
    ELEMENT_T *elements;
    int i;

    m_skillPtr = skillPtr;
    m_level = level;
    m_target = skillPtr->target;
    m_elmNum = levelCount[level - 1];
    m_elements = new ELEMENT_T[m_elmNum];
    sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    elements = m_elements;
    switch ( level )
    {
    case 3:
    case 4:
    {
        float offset[4];
        float mat[4][4];
        float tpos[4];
        float tposP[4];
        float sp[4];
        float spP[4];
        float ep[4];
        float epP[4];

        sceVu0CopyVector( tpos, skillPtr->tPos );
        ccTransPosW2P( tposP, tpos );
        for ( i = 0; i < m_elmNum; i++ )
        {
            elements[i].elm = new ccThunderElement;
            ccVu0ClearVector( offset );
            offset[0] = ccRandF( 300.0f );
            offset[2] = 2000.0f;
            sceVu0UnitMatrix( mat );
            sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
            sceVu0ApplyMatrix( offset, mat, offset );
            sceVu0AddVector( spP, tposP, offset );
            ccTransPosP2W( sp, spP );
            sceVu0CopyVector( epP, spP );
            epP[2] -= 2100.0f;
            ccTransPosP2W( ep, epP );
            if ( ccHitCheckLM2( sp, ep, 0x20000000 ) == -1.0f )
            {
                sceVu0CopyVector( ep, tpos );
            }
            sceVu0CopyVector( elements[i].elm->m_sp, sp );
            sceVu0CopyVector( elements[i].elm->m_ep, ep );
            sceVu0CopyVector( elements[i].elm->m_pos, sp );
            elements[i].elm->SetScale( 2.0f );
            elements[i].interval = i * 5;
            elements[i].status = 0;
            if ( i & 1 )
            {
                ccSeOn3DNote( 0x29, ep, 0x43 );
            }
        }
        break;
    }
    }
}

/*
================
ccThunderFallElement::~ccThunderFallElement
================
*/
ccThunderFallElement::~ccThunderFallElement()
{
    int i;

    for ( i = 0; i < m_elmNum; i++ )
    {
        delete m_elements[i].elm;
    }
    delete[] m_elements;
}

/*
================
ccThunderFallElement::Main
================
*/
void ccThunderFallElement::Main()
{
    ELEMENT_T *elements;
    ccEffectElement *elm;
    int count;
    int allEnd;
    int elmNum;

    elements = m_elements;
    count = m_count++;
    allEnd = 1;
    elmNum = m_elmNum;
    if ( ccSkillEntryCheck( m_skillPtr ) )
    {
        sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    }
    while ( elmNum-- )
    {
        elm = elements->elm;
        if ( !elm->m_delFlag )
        {
            if ( elements->interval-- < 0 )
            {
                elm->Main();
                if ( elm->m_endFlag && !elements->status )
                {
                    Shock( elm->m_ep );
                    elements->status++;
                }
            }
            allEnd = 0;
        }
        elements++;
    }
    int DAMAGE[4] = { 0, 10, 20, 30 };

    if ( count == DAMAGE[0] + 25 || count == DAMAGE[1] + 25 || count == DAMAGE[2] + 25 || count == DAMAGE[3] + 25 )
    {
        if ( ccSkillEntryCheck( m_skillPtr ) )
        {
            ccChar *creator = m_skillPtr->creator;
            float tPos[4];

            sceVu0CopyVector( tPos, m_skillPtr->tPos );
            int tType = m_skillPtr->tType;
            int ID = m_skillPtr->ID;

            ccSkillDamage2( creator, m_skillPtr->target, tPos, tType, m_skillPtr->acFlag, ID );
            if ( checkCameraShakeRange( tPos ) )
            {
                ccMenu->menuNoiz->SetNoizBs( 20 );
                cameraShake( 2, 2, 20, 2 );
            }
        }
    }
    if ( allEnd )
    {
        ccParticleGeneratorParam *gen;
        ccParticleForceFieldParam *ff;
        ccParticleGenerator *gp;

        m_delFlag = 1;
        gen = &effElementGeneratorTbl[2];
        ff = &effElementFFTbl[8];
        gp = new ccParticleGenerator( gen, ff, ff++, 0, 0 );
        if ( gp )
        {
            ccSetGeneratorPos( gp, m_tPos );
            gp->pTexMod = 156;
            startParticleGenerator( gp );
        }
    }
}

/*
================
ccThunderFallElement::Shock
================
*/
void ccThunderFallElement::Shock( float *pos )
{
    ccEffectElement *eff;
    float spd[4];
    float dirc[4];

    ccVu0ClearVector( dirc );
    ccVu0ClearVector( spd );
    if ( m_level == 4 )
    {
        eff = effExplode3( pos, spd, 1.0f, 2 );
        if ( eff )
        {
            eff->SetScaleAnm( 0.0f, 4.0f, 15.0f );
            eff->SetFade( 1.0f, 0.0f, 30.0f );
        }
        ccSeOn3DNote( 0x38, m_tPos, 0x48 );
    }
    else
    {
        effExplode3( pos, spd, 2.0f, 2 );
    }
    ccSeOn3DNote( 0x29, pos, 0x43 );
    effSkillBreakSE( pos, 0x40 );
}

/*
================
ccConvergenceElement::ccConvergenceElement
================
*/
ccConvergenceElement::ccConvergenceElement( ccSkill *skillPtr, int attr, int level )
{
    int levelCount[4] = { 3, 6, 8, 24 };
    float sp[4];
    float spP[4];
    float ep[4];
    float epP[4];
    float offset[4];
    float tpos[4];
    float tposP[4];
    float offset2[4];
    float mat[4][4];
    float dirc[4];
    float v0[4];
    ELEMENT_T *elements;

    m_skillPtr = skillPtr;
    m_target = skillPtr->target;
    m_level = level;
    m_elmNum = levelCount[level - 1];
    m_elements = new ELEMENT_T[m_elmNum];
    m_attr = attr;
    elements = m_elements;
    sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    m_generateSEOne = 0;
    m_moveSEOne = 0;
    m_shockSEOne = 0;
    switch ( attr )
    {
    case 8:
    {
        int i;

        for ( i = 0; i < m_elmNum; i++ )
        {
            m_elements[i].elm = new ccIceElement( abs( ccRand() & 3 ) + 4 );
        }
        break;
    }
    case 0x10:
    {
        int i;

        for ( i = 0; i < m_elmNum; i++ )
        {
            m_elements[i].elm = new ccFireBallElement;
        }
        break;
    }
    case 0x40:
    {
        int i;

        for ( i = 0; i < m_elmNum; i++ )
        {
            m_elements[i].elm = new ccPlasmaBallElement;
        }
        break;
    }
    case 0x80:
    {
        int i;

        for ( i = 0; i < m_elmNum; i++ )
        {
            m_elements[i].elm = new ccDarkBatElement;
            m_elements[i].elm->SetScale( 4.0f );
        }
        break;
    }
    case 0x20:
    {
        int i;

        for ( i = 0; i < m_elmNum; i++ )
        {
            m_elements[i].elm = new ccBlantchElement;
        }
        break;
    }
    default:
        ccASSERT( 0 );
        break;
    }
    switch ( level )
    {
    case 3:
    case 4:
    {
        int i;
        ccDrawElement *elm;

        sceVu0CopyVector( tpos, skillPtr->tPos );
        ccTransPosW2P( tposP, tpos );
        for ( i = 0; i < m_elmNum; i++ )
        {
            ccVu0ClearVector( offset );
            offset[0] = fabs( ccRandF( 500.0f ) ) + 50.0;
            sceVu0CopyVector( offset2, offset );
            offset2[0] += 300.0f;
            offset2[2] += 300.0f;
            sceVu0UnitMatrix( mat );
            sceVu0RotMatrixY( mat, mat, fabs( ccRandF( PI ) ) * -1.0 );
            sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
            sceVu0ApplyMatrix( spP, mat, offset );
            sceVu0AddVector( spP, tposP, spP );
            ccTransPosP2W( sp, spP );
            sceVu0ApplyMatrix( epP, mat, offset2 );
            sceVu0AddVector( epP, tposP, epP );
            ccTransPosP2W( ep, epP );
            sceVu0CopyVector( elements[i].elm->m_sp, sp );
            sceVu0CopyVector( elements[i].elm->m_ep, tpos );
            sceVu0CopyVector( elements[i].elm->m_pos, sp );
            elements[i].elm->SetScale( 0.7f );
            elements[i].elm->m_transparency = 0.0f;
            elements[i].interval = i / 3 * 5;
            elements[i].time = 0.0f;
            elements[i].status = 0;
            ccVu0ClearVector( dirc );
            dirc[1] = atan2f( spP[2] - tposP[2], ccGetDist( spP, tposP ) );
            dirc[2] = ccGetDirc( spP, tposP );
            sceVu0CopyVector( elements[i].elm->m_dirc, dirc );
            elm = elements[i].elm;
            elm->SetFade( 0.0f, 1.0f, 30.0f );
            elm->m_fadeAccel = 0.01f;
            elm->SetScaleAnm( 0.0f, 2.5f, 30.0f );
            elm->m_scaleAccel[0] = elm->m_scaleAccel[1] = elm->m_scaleAccel[2] = 0.01f;
            elm->SetPosAnm( sp, ep, 5.0f );
            sceVu0Normalize( v0, elm->m_speed );
            sceVu0ScaleVector( v0, v0, 5.0f );
            elements[i].life = 15;
        }
        break;
    }
    }
}

/*
================
ccConvergenceElement::~ccConvergenceElement
================
*/
ccConvergenceElement::~ccConvergenceElement()
{
    int i;

    for ( i = 0; i < m_elmNum; i++ )
    {
        delete m_elements[i].elm;
    }
    delete[] m_elements;
}

/*
================
ccConvergenceElement::Main
================
*/
#ifdef NON_MATCHING // 004ebc70 Main__20ccConvergenceElementFv OPEN: 142 of 758 words, register: i, elm and allEnd take s2, s1, s1/s3 where retail has s1, s3, s2
void ccConvergenceElement::Main()
{
    ELEMENT_T *elements;
    ccDrawElement *elm;
    float sp[4];
    float spP[4];
    float ep[4];
    float epP[4];
    float tpos[4];
    float tposP[4];
    float pos[4];
    float posP[4];
    int allEnd;
    float dirc[4];
    int elmNum;
    int generateSEOne;

    elements = m_elements;
    allEnd = 1;
    elmNum = m_elmNum;
    generateSEOne = m_generateSEOne;
    if ( ccSkillEntryCheck( m_skillPtr ) )
    {
        sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    }
    sceVu0CopyVector( tpos, m_tPos );
    ccTransPosW2P( tposP, tpos );
    switch ( m_level )
    {
    case 3:
    {
        float v[4];
        int i;

        for ( i = 0; i < elmNum; i++ )
        {
            if ( !elements[i].elm->m_delFlag )
            {
                if ( --elements[i].interval <= 0 )
                {
                    if ( !generateSEOne )
                    {
                        ccSeOn3D( 0x3f, m_tPos );
                        m_generateSEOne = 1;
                    }
                    elm = elements[i].elm;
                    elm->Main();
                    sceVu0CopyVector( sp, elm->m_sp );
                    sceVu0CopyVector( ep, elm->m_ep );
                    sceVu0CopyVector( pos, elm->m_pos );
                    ccTransPosW2P( spP, sp );
                    ccTransPosW2P( epP, ep );
                    ccTransPosW2P( posP, pos );
                    switch ( elements[i].status )
                    {
                    case 0:
                    {
                        int fadeEnd;
                        int scaleEnd;

                        fadeEnd = elm->AnimateFade();
                        scaleEnd = elm->AnimateScale();
                        if ( fadeEnd && scaleEnd )
                        {
                            if ( i == 0 )
                            {
                                MoveSE( elements[i].elm->m_pos );
                            }
                            elements[i].status++;
                        }
                        break;
                    }
                    case 1:
                        if ( elements[i].life-- < 0 || elm->AnimatePos() )
                        {
                            elements[i].status++;
                            elm->SetPosAnm( elm->m_pos, m_tPos, 10.0f );
                            sceVu0ScaleVector( v, elm->m_speed, 2.0f );
                            elm->SetSpeedAnm( elm->m_speed, v, 15.0f );
                            elements[i].life = 30;
                        }
                        break;
                    case 2:
                        if ( elements[i].life-- < 0 || elm->AnimatePos() )
                        {
                            Shock3( pos );
                            if ( i == elmNum - 1 && m_attr == 0x40 )
                            {
                                ccParticleGeneratorParam *gen;
                                ccParticleForceFieldParam *ff;
                                ccParticleGenerator *gp;

                                gen = &effElementGeneratorTbl[2];
                                ff = &effElementFFTbl[8];
                                // the original's quirk: see Shock4
                                gp = new ccParticleGenerator( gen, ff, ff++, 0, 0 );
                                if ( gp )
                                {
                                    ccSetGeneratorPos( gp, m_tPos );
                                    gp->pTexMod = 156;
                                    startParticleGenerator( gp );
                                }
                            }
                            ShockSE();
                            elm->m_delFlag = 1;
                            if ( checkCameraShakeRange( m_tPos ) )
                            {
                                ccMenu->menuNoiz->SetNoizBs( 20 );
                                cameraShake( 2, 2, 20, 2 );
                            }
                        }
                        break;
                    }
                }
                allEnd = 0;
            }
        }
        if ( allEnd )
        {
            m_delFlag = 1;
        }
        break;
    }
    case 4:
    {
        int allClash;

        allClash = 1;
        switch ( m_proccess )
        {
        case 0:
        {
            float v[4];
            int allCrash = 0; // the debug info records it; nothing reads it
            int i;

            for ( i = 0; i < elmNum; i++ )
            {
                elm = elements[i].elm;
                if ( !elm->m_delFlag )
                {
                    elm->Main();
                    sceVu0CopyVector( sp, elm->m_sp );
                    sceVu0CopyVector( ep, elm->m_ep );
                    sceVu0CopyVector( pos, elm->m_pos );
                    ccTransPosW2P( spP, sp );
                    ccTransPosW2P( epP, ep );
                    ccTransPosW2P( posP, pos );
                    switch ( elements[i].status )
                    {
                    case 0:
                        if ( --elements[i].interval <= 0 )
                        {
                            int fadeEnd;
                            int scaleEnd;

                            if ( !generateSEOne )
                            {
                                m_generateSEOne = 1;
                                ccSeOn3D( 0x3f, elements[i].elm->m_pos );
                            }
                            fadeEnd = elm->AnimateFade();
                            scaleEnd = elm->AnimateScale();
                            if ( fadeEnd && scaleEnd )
                            {
                                if ( m_attr == 3 )
                                {
                                    if ( ( i & 3 ) == 0 )
                                    {
                                        MoveSE( elm->m_pos );
                                    }
                                }
                                else
                                {
                                    MoveSE( elm->m_pos );
                                }
                                elements[i].status++;
                            }
                        }
                        allClash = 0;
                        break;
                    case 1:
                        if ( elements[i].life-- < 0 || elm->AnimatePos() )
                        {
                            elements[i].status++;
                            elm->SetPosAnm( elm->m_pos, m_tPos, 10.0f );
                            sceVu0ScaleVector( v, elm->m_speed, 2.0f );
                            elm->SetSpeedAnm( elm->m_speed, v, 15.0f );
                            elements[i].life = 15;
                        }
                        allClash = 0;
                        break;
                    case 2:
                        if ( elements[i].life-- < 0 || elm->AnimatePos() )
                        {
                            int ringTex;

                            ringTex = -1;
                            switch ( m_attr & 0xfc )
                            {
                            case 0x40:
                            case 8:
                                ringTex = 161;
                                break;
                            case 0x10:
                                ringTex = 162;
                                break;
                            case 4:
                                ringTex = 167;
                                break;
                            case 0x80:
                                ringTex = 165;
                                break;
                            case 0x20:
                                ringTex = 164;
                                break;
                            }
                            if ( ringTex != -1 )
                            {
                                ccVu0ClearVector( dirc );
                                dirc[1] = ccRandF( PI );
                                dirc[2] = ccRandF( PI );
                                effSummonRingElement( pos, dirc, ringTex );
                            }
                            ShockSE();
                            elements[i].status++;
                            if ( checkCameraShakeRange( m_tPos ) )
                            {
                                ccMenu->menuNoiz->SetNoizBs( 20 );
                                cameraShake( 2, 2, 20, 2 );
                            }
                        }
                        allClash = 0;
                        break;
                    }
                }
            }
            if ( allClash )
            {
                m_proccess++;
            }
            break;
        }
        case 1:
        {
            float p[4];
            ELEMENT_T *elements;
            int i;

            elements = m_elements;
            for ( i = 0; i < elmNum; i++ )
            {
                elements[i].elm->Main();
            }
            if ( m_count++ == 30 )
            {
                Shock4( m_tPos );
                sceVu0CopyVector( p, m_tPos );
                ccSeOn3D( 0x38, p );
                ccSeOn3D( 0x23, p );
                if ( m_attr == 8 )
                {
                    ccSeOn3DNote( 0x42, p, 0x30 );
                }
                if ( checkCameraShakeRange( p ) )
                {
                    ccMenu->menuNoiz->SetNoizBs( 20 );
                    cameraShake( 2, 2, 20, 2 );
                }
                m_delFlag = 1;
            }
            break;
        }
        }
        break;
    }
    }
}
#endif

/*
================
ccConvergenceElement::MoveSE
================
*/
void ccConvergenceElement::MoveSE( float *pos )
{
    if ( !m_moveSEOne )
    {
        m_moveSEOne = 1;
        switch ( m_attr )
        {
        case 0x80:
            ccSeOn3DNote( 0xbb, m_tPos, 0x48 );
            break;
        default:
            ccSeOn3D( 0x40, pos );
            break;
        }
    }
}

/*
================
ccConvergenceElement::ShockSE
================
*/
void ccConvergenceElement::ShockSE()
{
    float pos[4];

    sceVu0CopyVector( pos, m_tPos );
    switch ( m_attr )
    {
    case 8:
        if ( m_level == 3 )
        {
            if ( !m_shockSEOne )
            {
                m_shockSEOne = 1;
                ccSeOn3DNote( 0x42, pos, 0x30 );
                ccSeOn3D( 0x23, pos );
                ccSeOn3DNote( 0x38, pos, 0x48 );
            }
        }
        else
        {
            ccSeOn3D( 0x41, pos );
        }
        break;
    case 0x80:
        ccSeOn3DNote( 0xaa, m_tPos, 0x34 );
        break;
    default:
        effSkillBreakSE( pos, m_attr );
        break;
    }
}

/*
================
ccConvergenceElement::Shock3
================
*/
void ccConvergenceElement::Shock3( float *_pos )
{
    float v;
    float r[4];

    ccVu0ClearVector( r );
    r[0] = DEG2RAD( -16384 );
    r[2] = ccRandF( PI );
    v = 45.0f;
    switch ( m_attr & 0xfc )
    {
    case 8:
        effRadiateSomething2( _pos, r, v, m_attr & 0xfc, m_level * 5 / 2 );
        break;
    case 0x10:
        effSmokeRock( _pos, r, v, 0, 1, 0 );
        effRadiateSomething2( _pos, r, v, m_attr, 1 );
        break;
    }
}

/*
================
ccConvergenceElement::Shock4
================
*/
void ccConvergenceElement::Shock4( float *_pos )
{
    float v;
    float r[4];

    ccVu0ClearVector( r );
    r[0] = DEG2RAD( -16384 );
    r[2] = ccRandF( PI );
    v = 45.0f;
    switch ( m_attr )
    {
    case 0x10:
    {
        float s;
        float spd[4];
        ccEffectElement *eff;

        ccVu0ClearVector( spd );
        s = 5.0f;
        eff = effExplode3( _pos, spd, s, 0 );
        if ( eff )
        {
            eff->SetScaleAnm( 1.0f, s, 15.0f );
        }
        break;
    }
    case 8:
    {
        float s;
        float spd[4];
        ccEffectElement *eff;

        ccVu0ClearVector( spd );
        s = 5.0f;
        eff = effExplode3( _pos, spd, s, 1 );
        if ( eff )
        {
            eff->SetScaleAnm( 1.0f, s, 15.0f );
        }
        effRadiateSomething( _pos, r, v, m_attr & 0xfc, m_level * 5 / 2 );
        break;
    }
    case 0x20:
    {
        float s;
        float spd[4];
        ccEffectElement *eff;

        ccVu0ClearVector( spd );
        s = 5.0f;
        eff = effExplode3( _pos, spd, s, 3 );
        if ( eff )
        {
            eff->SetScaleAnm( 1.0f, s, 15.0f );
        }
        break;
    }
    case 0x40:
    {
        float s;
        float spd[4];
        ccEffectElement *eff;
        ccParticleGeneratorParam *gen;
        ccParticleForceFieldParam *ff;
        ccParticleGenerator *gp;

        ccVu0ClearVector( spd );
        s = 5.0f;
        eff = effExplode3( _pos, spd, s, 2 );
        if ( eff )
        {
            eff->SetScaleAnm( 1.0f, s, 15.0f );
        }
        gen = &effElementGeneratorTbl[2];
        ff = &effElementFFTbl[8];
        // the original's quirk: the arguments are evaluated right to left, so the first force field
        // comes out as the entry after ff and the second as ff itself
        gp = new ccParticleGenerator( gen, ff, ff++, 0, 0 );
        if ( gp )
        {
            ccSetGeneratorPos( gp, m_tPos );
            gp->pTexMod = 156;
            startParticleGenerator( gp );
        }
        effRadiateSomething( _pos, r, v, m_attr & 0xfc, m_level * 5 / 2 );
        break;
    }
    case 0x80:
    {
        float s;
        float spd[4];
        ccEffectElement *eff;

        ccVu0ClearVector( spd );
        s = 5.0f;
        eff = effExplode3( _pos, spd, s, 4 );
        if ( eff )
        {
            eff->SetScaleAnm( 1.0f, s, 15.0f );
        }
        effRadiateSomething( _pos, r, v, m_attr & 0xfc, m_level * 5 / 2 );
        break;
    }
    }
    if ( checkCameraShakeRange( m_tPos ) )
    {
        ccMenu->menuNoiz->SetNoizBs( 20 );
        cameraShake( 2, 2, 20, 2 );
    }
}

/*
================
ccSummonsSystemElement::ccSummonsSystemElement
================
*/
ccSummonsSystemElement::ccSummonsSystemElement( ccSkill *skillPtr, int attr, int level )
{
    int energyTex;
    float tpos[4];

    sceVu0CopyVector( tpos, skillPtr->tPos );
    m_skillPtr = skillPtr;
    m_target = skillPtr->target;
    m_attr = attr & 0xfc;
    m_level = level;
    sceVu0CopyVector( m_pos, tpos );
    switch ( m_attr )
    {
    case 0x10:
        m_effSummon = new ccFireSummonElement( skillPtr, level );
        energyTex = 135;
        break;
    case 8:
        m_effSummon = new ccWaterSummonsElement( skillPtr, level );
        energyTex = 134;
        break;
    case 0x40:
        m_effSummon = new ccThunderSummonsElement( skillPtr, level );
        energyTex = 136;
        break;
    case 0x20:
        m_effSummon = new ccTreeSummonsElement( skillPtr, level );
        energyTex = 137;
        break;
    case 0x80:
        m_effSummon = new ccDarkSummonsElement( skillPtr, level );
        energyTex = 138;
        break;
    case 4:
        m_effSummon = new ccSoilSummonsElement( skillPtr, level );
        energyTex = 140;
        break;
    default:
        m_effSummon = new ccGoblinSummonsElement( skillPtr, level );
        energyTex = 139;
        break;
    }
    sceVu0CopyVector( tpos, skillPtr->tPos );
    tpos[2] += 10.0f;
    m_effCircle = new ccMagicCircleElement( attr );
    sceVu0CopyVector( m_effCircle->m_pos, tpos );
    m_effCircle->m_transparency = 0.0f;
    m_effCircle->SetScale( 0.0f );
    m_effCircle->ScaleTo( 5.0f, 15.0f );
    m_effCircle->FadeTo( 1.0f, 15.0f );
    ccEffectElementManager::Instance()->Entry( m_effCircle );

    float gp[4];
    float vp[4];
    float rp[4];
    float fp[4];

    gp[0] = 3.0f;
    gp[1] = 1.0f;
    gp[2] = m_level * 80;
    gp[3] = 0.0f;
    vp[0] = 10.0f;
    vp[1] = 0.5f;
    vp[2] = 100.0f;
    vp[3] = 1.0f;
    rp[0] = 100.0f;
    rp[1] = 20.0f;
    rp[2] = 500.0f;
    rp[3] = 0.5f;
    fp[0] = 15.0f;
    fp[1] = 30.0f;
    fp[2] = 15.0f;
    fp[3] = 1.0f;
    effEnergyGrow( m_pos, gp, vp, rp, fp, 60, energyTex );
    ccSeOn3DNote( 0x38, m_pos, 0x48 );
}

/*
================
ccSummonsSystemElement::~ccSummonsSystemElement
================
*/
ccSummonsSystemElement::~ccSummonsSystemElement()
{
    if ( m_effSummon )
    {
        delete m_effSummon;
    }
}

/*
================
ccSummonsSystemElement::Main
================
*/
#ifdef NON_MATCHING // 004ed840 Main__22ccSummonsSystemElementFv OPEN: 34 of 78 words, size/frame: retail reads the circle's m_status[1] (scaleEnd) and nothing uses it; no spelling keeps the load
void ccSummonsSystemElement::Main()
{
    ccMagicCircleElement *eff;
    int fadeEnd;
    int scaleEnd;

    eff = m_effCircle;
    if ( eff )
    {
        fadeEnd = 0;
        switch ( eff->m_status[0] )
        {
        case 1:
            if ( m_count++ == 60 )
            {
                eff->FadeOut( 0.0f, 30.0f );
                eff->m_status[0]++;
            }
            break;
        case 3:
            fadeEnd = 1;
            break;
        }
        scaleEnd = eff->m_status[1];
        if ( fadeEnd )
        {
            eff->m_delFlag = 1;
            m_effCircle = 0;
            m_proccess++;
        }
    }
    if ( m_count >= 30 )
    {
        if ( !m_effSummon->m_delFlag )
        {
            m_effSummon->Main();
        }
        else if ( !m_effCircle )
        {
            m_delFlag = 1;
        }
    }
}
#endif

/*
================
ccDarkUpheavalMngrElement::ccDarkUpheavalMngrElement
================
*/
ccDarkUpheavalMngrElement::ccDarkUpheavalMngrElement( ccSkill *skillPtr, int level )
{
    int attr;
    ccEffectElement *elm = 0; // the debug info records it; nothing reads it
    float tpos[4];
    float tposP[4];
    float ep[4];
    float epP[4];

    m_skillPtr = skillPtr;
    m_level = level;
    m_target = skillPtr->target;
    attr = skillPtr->param->type & 0xfc;
    m_attr = attr;
    sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    sceVu0CopyVector( tpos, skillPtr->tPos );
    ccTransPosW2P( tposP, tpos );
    sceVu0CopyVector( epP, tposP );
    epP[2] -= 500.0f;
    ccTransPosP2W( ep, epP );
    if ( ccHitCheckLM2( tpos, ep, 0x20000000 ) != -1.0f )
    {
        sceVu0CopyVector( m_pos, ep );
        sceVu0CopyVector( m_sp, ep );
        sceVu0CopyVector( m_ep, ep );
    }
    else
    {
        sceVu0CopyVector( m_pos, tpos );
        sceVu0CopyVector( m_sp, tpos );
        sceVu0CopyVector( m_ep, tpos );
    }
}

/*
================
ccDarkUpheavalMngrElement::~ccDarkUpheavalMngrElement
================
*/
ccDarkUpheavalMngrElement::~ccDarkUpheavalMngrElement()
{
}

/*
================
ccDarkUpheavalMngrElement::Main
================
*/
void ccDarkUpheavalMngrElement::Main()
{
    int count;
    int level;
    int s;

    if ( ccSkillEntryCheck( m_skillPtr ) )
    {
        sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    }
    count = m_count++;
    level = m_level;
    if ( count == 0 )
    {
        ccSeOn3DNote( 0xbf, m_pos, 0x48 );
    }
    if ( count == 20 || count == 22 || count == 24 || count == 26 )
    {
        s = ( count - 20 ) / 2 + 1;
        _Entry( s );
    }
    if ( count == 40 || count == 42 || count == 44 || count == 46 )
    {
        s = ( count - 40 ) / 2 + 5;
        _Entry( s );
    }
    if ( count == 60 || count == 62 || count == 64 || count == 66 )
    {
        s = ( count - 60 ) / 2 + 9;
        _Entry( s );
    }
    if ( level == 4 && ( count == 80 || count == 82 || count == 84 || count == 86 ) )
    {
        s = ( count - 80 ) / 2 + 13;
        _Entry( s );
    }
    if ( count == 80 || count == 100 || count == 120 || ( level == 4 && count == 140 ) )
    {
        if ( ccSkillEntryCheck( m_skillPtr ) )
        {
            ccSkillElementDamage( m_skillPtr );
        }
        ccSeOn3DNote( 0xab, m_tPos, 0x38 );
    }
    if ( ( level == 3 && count == 126 ) || ( level == 4 && count == 146 ) )
    {
        m_delFlag = 1;
    }
}

/*
================
ccDarkUpheavalMngrElement::_Entry
================
*/
ccEffectElement *ccDarkUpheavalMngrElement::_Entry( int s )
{
    ccEffectElement *elm;
    float d;
    float r;
    float pp[4];
    float rr[4];
    int sc = 0; // the debug info records it; nothing reads it
    short pillarDegTbl[16] = { 0x0000, (short)0x8000, 0x4000, (short)0xc000, 0x6000, (short)0xe000, 0x2000, (short)0xa000, (short)0xc000, 0x4000, 0x0000, (short)0x8000, 0x2000, (short)0xa000, 0x6000, (short)0xe000 };

    elm = new ccDarkHandElement;
    elm->m_life = 80;
    if ( s < 5 )
    {
        r = 150.0f;
    }
    else if ( s < 9 )
    {
        r = 200.0f;
    }
    else if ( s < 13 )
    {
        r = 300.0f;
    }
    else
    {
        r = 400.0f;
    }
    d = DEG2RAD( pillarDegTbl[s - 1] );
    sceVu0CopyVector( pp, m_pos );
    pp[0] += r * cosf( d );
    pp[1] += r * sinf( d );
    sceVu0CopyVector( elm->m_pos, pp );
    sceVu0CopyVector( elm->m_sp, pp );
    ccVu0ZeroVector( rr );
    rr[2] = DEG2RAD( (short)( RAD2DEG( d ) + 32767 + 16385 ) );
    sceVu0CopyVector( elm->m_dirc, rr );
    elm->SetScale( 1.0f + fabs( ccRandF( 1.5f ) ) );
    if ( ccEffectElementManager::Instance()->Entry( elm ) == false )
    {
        delete elm;
        elm = 0;
    }
    return elm;
}

/*
================
ccIceUpheavalMngrElement::ccIceUpheavalMngrElement
================
*/
ccIceUpheavalMngrElement::ccIceUpheavalMngrElement( ccSkill *skillPtr, int level )
{
    int i;

    m_skillPtr = skillPtr;
    m_attr = skillPtr->param->type & 0xfc;
    m_level = level;
    m_target = skillPtr->target;
    sceVu0CopyVector( m_pos, skillPtr->tPos );
    sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    for ( i = 0; i < 128; i++ )
    {
        m_elements[i].elm = 0;
        m_elements[i].status = 0;
    }
    m_bigIce = 0;
    switch ( level )
    {
    case 3:
        _SetupLevel3();
        break;
    case 4:
        _SetupLevel4();
        break;
    }
}

/*
================
ccIceUpheavalMngrElement::~ccIceUpheavalMngrElement
================
*/
ccIceUpheavalMngrElement::~ccIceUpheavalMngrElement()
{
    int i;

    delete m_bigIce;
    for ( i = 0; i < 128; i++ )
    {
        if ( m_elements[i].elm )
        {
            delete m_elements[i].elm;
        }
    }
}

/*
================
ccIceUpheavalMngrElement::Delete
================
*/
void ccIceUpheavalMngrElement::Delete()
{
    float v;
    float d[4];
    float s[4];
    ccEffect *eff;

    v = 45.0f;
    ccVu0ClearVector( s );
    for ( int i = 0; i < 8; i++ )
    {
        d[1] = PI / 4.0f;
        d[2] = ccRandF( PI );
        s[0] = s[1] = s[2] = fabs( ccRandF( 2.0f ) ) + 1.0f;
        eff = effRadiateSomething( m_pos, d, v, 8, 4 );
        if ( eff )
        {
            sceVu0CopyVector( eff->scale, s );
        }
    }
    for ( int i = 0; i < 24; i++ )
    {
        d[1] = DEG2RAD( -16384 );
        d[2] = ccRandF( PI );
        s[0] = s[1] = s[2] = fabs( ccRandF( 2.0f ) ) + 1.0f;
        eff = effRadiateSomething2( m_pos, d, v, 8, 4 );
        if ( eff )
        {
            sceVu0CopyVector( eff->scale, s );
        }
    }
    for ( int i = 0; i < 5; i++ )
    {
        d[1] = PI / 4.0f;
        d[2] = ccRandF( PI );
        effSummonRingElement( m_pos, d, 161 );
    }
    m_delFlag = 1;
}

/*
================
ccIceUpheavalMngrElement::Main
================
*/
void ccIceUpheavalMngrElement::Main()
{
    if ( ccSkillEntryCheck( m_skillPtr ) )
    {
        sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    }
    switch ( m_level )
    {
    case 3:
        _Level3();
        break;
    case 4:
        _Level4();
        break;
    }
}

/*
================
ccIceUpheavalMngrElement::_Level3
================
*/
void ccIceUpheavalMngrElement::_Level3()
{
    ELEMENT_T *elements;
    ccEffectElement *elm;
    int fadeEnd;
    int scaleEnd;
    int allEnd;
    int i;

    elements = m_elements;
    allEnd = fadeEnd = 1;
    for ( i = 0; i < 128; i++ )
    {
        if ( elements[i].status )
        {
            elm = elements[i].elm;
            elm->Main();
            fadeEnd = elm->AnimateFade();
            scaleEnd = elm->AnimateScale();
            if ( !fadeEnd || !scaleEnd )
            {
                allEnd = 0;
            }
        }
    }
    switch ( m_proccess )
    {
    case 0:
        if ( m_count++ == 15 )
        {
            m_count = 0;
            m_proccess++;
        }
        break;
    case 1:
    {
        int GENERATE[4] = { 8, 16, 24, 32 };
        int DAMAGE[2] = { 12, 24 };
        int count;

        count = m_count++;
        if ( count == GENERATE[0] || count == GENERATE[1] || count == GENERATE[2] || count == GENERATE[3] )
        {
            if ( _Entry( 32, 11 ) == -1 )
            {
                m_proccess++;
                m_count = 0;
            }
            ccSeOn3DNote( 0x38, m_tPos, 0x43 );
            if ( checkCameraShakeRange( m_tPos ) )
            {
                cameraShake( 2, 2, 10, 2 );
            }
            ccMenu->menuNoiz->SetNoizBs( 20 );
        }
        if ( count == DAMAGE[0] || count == DAMAGE[1] )
        {
            if ( ccSkillEntryCheck( m_skillPtr ) )
            {
                ccSkillElementDamage( m_skillPtr );
            }
        }
        break;
    }
    case 2:
        if ( allEnd && m_count++ == 30 )
        {
            ccSeOn3DNote( 0x42, m_tPos, 0x30 );
            ccSeOn3D( 0x23, m_tPos );
            if ( checkCameraShakeRange( m_tPos ) )
            {
                cameraShake( 2, 2, 30, 0 );
            }
            if ( ccSkillEntryCheck( m_skillPtr ) )
            {
                ccSkillElementDamage( m_skillPtr );
            }
            Delete();
        }
        break;
    }
}

/*
================
ccIceUpheavalMngrElement::_Level4
================
*/
void ccIceUpheavalMngrElement::_Level4()
{
    ccEffectElement *bigIce;
    ELEMENT_T *elements;
    ccEffectElement *elm;
    int fadeEnd;
    int scaleEnd;
    int allEnd;
    int count;
    int i;

    bigIce = m_bigIce;
    elements = m_elements;
    allEnd = fadeEnd = 1;
    count = m_count++;
    bigIce->Main();
    for ( i = 0; i < 128; i++ )
    {
        if ( elements[i].status )
        {
            elm = elements[i].elm;
            elm->Main();
            fadeEnd = elm->AnimateFade();
            scaleEnd = elm->AnimateScale();
            if ( !fadeEnd || !scaleEnd )
            {
                allEnd = 0;
            }
        }
    }
    switch ( m_proccess )
    {
    case 0:
        if ( count == 0 )
        {
            ccSeOn3D( 0xe3, m_tPos );
        }
        else if ( count == 15 )
        {
            ccParticleGeneratorParam *gen;
            ccParticleForceFieldParam *ff;
            ccParticleGenerator *gp;

            gen = &effElementGeneratorTbl[10];
            ff = &effElementFFTbl[18];
            gp = new ccParticleGenerator( gen, ff, 0, 0, 0 );
            ccSetGeneratorPos( gp, m_pos );
            gp->pTexMod = 115;
            startParticleGenerator( gp );
            scFadeDef->EntryFlash( 15, 0x80e0ffff, 0.0f, 0.0f, 512.0f, 384.0f );
            m_proccess++;
            m_count = 0;
        }
        bigIce->AnimateFade();
        break;
    case 1:
        scaleEnd = bigIce->AnimateScale();
        if ( scaleEnd )
        {
            m_count = 0;
            m_proccess++;
        }
        break;
    case 2:
        if ( ( count & 7 ) == 7 )
        {
            if ( _Entry( 128, 43 ) == -1 )
            {
                m_count = 0;
                m_proccess++;
            }
            if ( count == 15 || count == 23 || count == 31 )
            {
                ccSeOn3DNote( 0x38, m_tPos, 0x43 );
                if ( checkCameraShakeRange( m_tPos ) )
                {
                    cameraShake( 0, 2, 10, 0 );
                }
                if ( ccSkillEntryCheck( m_skillPtr ) )
                {
                    ccSkillElementDamage( m_skillPtr );
                }
            }
        }
        break;
    case 3:
        if ( allEnd && count == 15 )
        {
            ccSeOn3D( 0x23, m_tPos );
            ccSeOn3DNote( 0x42, m_tPos, 0x30 );
            if ( checkCameraShakeRange( m_tPos ) )
            {
                cameraShake( 2, 2, 10, 0 );
            }
            if ( ccSkillEntryCheck( m_skillPtr ) )
            {
                ccSkillElementDamage( m_skillPtr );
            }
            Delete();
        }
        break;
    }
}

/*
================
ccIceUpheavalMngrElement::_Entry
================
*/
int ccIceUpheavalMngrElement::_Entry( int elmMax, int cnt )
{
    ELEMENT_T *elements;
    int index;
    int i;

    index = -1;
    elements = m_elements;
    while ( cnt-- )
    {
        index = -1;
        for ( i = 0; i < elmMax; i++ )
        {
            if ( !elements[i].status )
            {
                index = i;
                break;
            }
        }
        if ( index == -1 )
        {
            return -1;
        }
        elements[index].status = 1;
    }
    return index;
}

/*
================
ccIceUpheavalMngrElement::_SetupLevel3
================
*/
void ccIceUpheavalMngrElement::_SetupLevel3()
{
    ccEffectElement *elm;
    ELEMENT_T *elements;
    float ss[4];
    float es[4];
    int i;

    elements = m_elements;
    ccVu0ClearVector( ss );
    ccVu0ClearVector( es );
    es[0] = es[1] = 1.0f;
    es[2] = 5.0f;
    for ( i = 0; i < 32; i++ )
    {
        elm = new ccIceElement( 6 );
        sceVu0CopyVector( elm->m_pos, m_pos );
        elm->m_dirc[1] = fabs( ccRandF( PI ) );
        elm->m_dirc[2] = ccRandF( PI );
        elm->SetScaleAnm( ss, es, 8.0f );
        elm->SetFade( 0.0f, 1.0f, 4.0f );
        elements[i].elm = elm;
        elements[i].status = 0;
    }
}

/*
================
ccIceUpheavalMngrElement::_SetupLevel4
================
*/
void ccIceUpheavalMngrElement::_SetupLevel4()
{
    float ss[4];
    float es[4];
    float r;
    float yrad;
    float zrad;
    float posP[4];
    float spP[4];
    float accel[4];
    ccEffectElement *elm;
    ELEMENT_T *elements;
    int i;

    r = 300.0f;
    ccTransPosW2P( posP, m_pos );
    ccVu0ClearVector( ss );
    ccVu0ClearVector( es );
    ccVu0ClearVector( accel );
    ss[0] = ss[1] = 3.0f;
    ss[2] = 0.01f;
    es[0] = es[1] = 3.0f;
    es[2] = 10.0f;
    accel[2] = 0.05f;
    m_bigIce = new ccIceElement( 8 );
    sceVu0CopyVector( m_bigIce->m_pos, m_pos );
    m_bigIce->SetScaleAnm( ss, es, 15.0f );
    sceVu0CopyVector( m_bigIce->m_scaleAccel, accel );
    m_bigIce->SetFade( 0.0f, 1.0f, 15.0f );
    elements = m_elements;
    ccVu0ClearVector( ss );
    ccVu0ClearVector( es );
    es[0] = es[1] = 1.0f;
    for ( i = 0; i < 128; i++ )
    {
        elm = new ccIceElement( 8 );
        yrad = fabs( ccRandF( PI * 0.3f ) ) - 1.5707963705062866;
        zrad = ccRandF( PI );
        elm->m_dirc[1] = yrad;
        elm->m_dirc[2] = zrad;
        zrad += PI / 2.0f;
        if ( zrad > PI )
        {
            zrad -= 2.0f * PI;
        }
        sceVu0CopyVector( spP, posP );
        spP[0] += cosf( zrad ) * r;
        spP[1] += sinf( zrad ) * r;
        ccTransPosP2W( elm->m_pos, spP );
        es[2] = 2.0f;
        elm->SetScaleAnm( ss, es, 8.0f );
        elm->SetFade( 0.0f, 1.0f, 4.0f );
        elements[i].elm = elm;
        elements[i].status = 0;
    }
}

/*
================
ccTreeUpheavalMngrElement::ccTreeUpheavalMngrElement
================
*/
ccTreeUpheavalMngrElement::ccTreeUpheavalMngrElement( ccSkill *skillPtr, int level )
{
    float tpos[4];
    float tposP[4];

    m_skillPtr = skillPtr;
    m_level = level;
    m_target = skillPtr->target;
    sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    sceVu0CopyVector( tpos, skillPtr->tPos );
    ccTransPosW2P( tposP, skillPtr->tPos );
    sceVu0CopyVector( m_pos, tpos );
    sceVu0CopyVector( m_sp, tpos );
    m_bigTree = 0;
    m_gpLeaf = 0;
    m_anmRoots = 0;
    switch ( level )
    {
    case 3:
        _SetupLevel3();
        break;
    case 4:
        _SetupLevel4();
        break;
    }
}

/*
================
ccTreeUpheavalMngrElement::~ccTreeUpheavalMngrElement
================
*/
ccTreeUpheavalMngrElement::~ccTreeUpheavalMngrElement()
{
    if ( m_gpLeaf )
    {
        m_gpLeaf->SetPause( 0 );
        m_gpLeaf->ParticleKill();
    }
    if ( m_bigTree )
    {
        delete m_bigTree;
    }
    if ( m_anmRoots )
    {
        delete m_anmRoots;
    }
}

/*
================
ccTreeUpheavalMngrElement::Main
================
*/
void ccTreeUpheavalMngrElement::Main()
{
    if ( ccSkillEntryCheck( m_skillPtr ) )
    {
        sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    }
    if ( m_level == 3 )
    {
        _Level3();
    }
    else
    {
        _Level4();
    }
}

/*
================
ccTreeUpheavalMngrElement::_Level3
================
*/
void ccTreeUpheavalMngrElement::_Level3()
{
    int level;
    int count;
    int s;

    level = m_level; // the debug info records it; nothing reads it
    count = m_count++;
    if ( count == 35 || count == 37 || count == 39 || count == 41 )
    {
        ccEffectElement *elm;

        s = ( count - 35 ) / 2 + 1;
        elm = _EntryLevel4( s );
        if ( elm )
        {
            elm->SetScale( 3.0f );
        }
    }
    else if ( count == 55 || count == 57 || count == 59 || count == 61 )
    {
        ccEffectElement *elm;

        s = ( count - 55 ) / 2 + 5;
        elm = _EntryLevel4( s );
        if ( elm )
        {
            elm->SetScale( 3.0f );
        }
    }
    else if ( count == 75 || count == 77 || count == 79 || count == 81 )
    {
        ccEffectElement *elm;

        s = ( count - 75 ) / 2 + 9;
        elm = _EntryLevel4( s );
        if ( elm )
        {
            elm->SetScale( 3.0f );
        }
    }
    if ( count == 49 || count == 69 || count == 89 )
    {
        if ( ccSkillEntryCheck( m_skillPtr ) )
        {
            ccSkillElementDamage( m_skillPtr );
        }
        ccSeOn3DNote( 0x38, m_tPos, 0x43 );
        if ( checkCameraShakeRange( m_tPos ) )
        {
            cameraShake( 0, 2, 10, 0 );
        }
    }
    else if ( count == 111 )
    {
        m_delFlag = 1;
    }
}

/*
================
ccTreeUpheavalMngrElement::_Level4
================
*/
void ccTreeUpheavalMngrElement::_Level4()
{
    ccAnimateObject *animate;
    ccClump *bigTree;
    ccAnm *roots;
    float offset[4];
    float pos[4];
    float scale[4];
    float dirc[4];
    float t;
    int count;
    int level;

    animate = &m_treeAnimate;
    bigTree = m_bigTree;
    roots = m_anmRoots;
    sceVu0CopyVector( pos, animate->m_pos );
    sceVu0CopyVector( dirc, animate->m_dirc );
    sceVu0CopyVector( scale, animate->m_scale );
    t = animate->m_transparency;
    bigTree->SetMatrix_PosRotZYXScale( pos, dirc, scale );
    bigTree->SetTransparency( t );
    bigTree->Draw();
    roots->Animate();
    sceVu0ScaleVector( scale, scale, 0.5f );
    roots->SetMatrix_PosRotZYXScale( pos, dirc, scale );
    roots->SetLocalTp( t );
    roots->Draw();
    level = m_level; // the debug info records it; nothing reads it
    switch ( m_proccess )
    {
    case 0:
    {
        int LIFTUP = 0; // the debug info records these; the bytes hold only their values
        int STOP = 0;
        int WAIT = 0;
        int cnt;
        int moveEnd;
        float spP[4];
        int fadeEnd;
        int scaleEnd;

        cnt = m_count++;
        moveEnd = 0;
        ccTransPosW2P( spP, m_sp );
        sceVu0CopyVector( offset, m_treeOffset );
        if ( cnt == 0 )
        {
            offset[2] = -500.0f;
            animate->m_speed[0] = animate->m_speed[1] = animate->m_speed[2] = 45.0f;
            ccSeOn3D( 0x38, m_tPos );
            ccSeOn3D( 0x43, m_tPos );
        }
        else
        {
            offset[2] += 25.0f;
            if ( offset[2] >= 0.0f )
            {
                offset[2] = 0.0f;
                moveEnd = 1;
            }
        }
        sceVu0AddVector( spP, spP, offset );
        sceVu0CopyVector( m_treeOffset, offset );
        ccTransPosP2W( animate->m_pos, spP );
        fadeEnd = animate->AnimateFade();
        scaleEnd = animate->AnimateScale();
        if ( fadeEnd && scaleEnd )
        {
            if ( moveEnd )
            {
                m_gpLeaf->SetPause( 0 );
                m_count = 0;
                m_proccess++;
            }
        }
        break;
    }
    case 1:
    {
        int s;

        count = m_count++;
        if ( count == 35 || count == 37 || count == 39 || count == 41 )
        {
            s = ( count - 35 ) / 2 + 1;
            _EntryLevel4( s );
        }
        else if ( count == 55 || count == 57 || count == 59 || count == 61 )
        {
            s = ( count - 55 ) / 2 + 5;
            _EntryLevel4( s );
        }
        else if ( count == 75 || count == 77 || count == 79 || count == 81 )
        {
            s = ( count - 75 ) / 2 + 9;
            _EntryLevel4( s );
        }
        else if ( count == 95 || count == 97 || count == 99 || count == 101 )
        {
            s = ( count - 95 ) / 2 + 13;
            _EntryLevel4( s );
        }
        if ( count == 49 || count == 69 || count == 89 || count == 109 )
        {
            if ( ccSkillEntryCheck( m_skillPtr ) )
            {
                ccSkillElementDamage( m_skillPtr );
            }
            ccSeOn3DNote( 0x38, m_tPos, 0x43 );
            if ( checkCameraShakeRange( m_tPos ) )
            {
                cameraShake( 0, 2, 10, 0 );
            }
        }
        if ( count == 131 )
        {
            animate->SetFade( 1.0f, 0.0f, 10.0f );
            animate->SetScaleAnm( 5.0f, 0.0f, 10.0f );
            m_proccess++;
        }
        break;
    }
    case 2:
    {
        int fadeEnd;
        int scaleEnd;

        fadeEnd = animate->AnimateFade();
        scaleEnd = animate->AnimateScale();
        if ( fadeEnd && scaleEnd )
        {
            m_delFlag = 1;
        }
        break;
    }
    }
}

/*
================
ccTreeUpheavalMngrElement::_EntryLevel4
================
*/
ccEffectElement *ccTreeUpheavalMngrElement::_EntryLevel4( int s )
{
    ccEffectElement *eff;
    float d;
    float r;
    float pp[4];
    float rr[4];
    short pillarDegTbl[16] = { 0x0000, (short)0x8000, 0x4000, (short)0xc000, 0x6000, (short)0xe000, 0x2000, (short)0xa000, (short)0xc000, 0x4000, 0x0000, (short)0x8000, 0x2000, (short)0xa000, 0x6000, (short)0xe000 };

    eff = new ccTreeUpheavalElement( -1 );
    if ( eff )
    {
        eff->m_life = 80;
        if ( s < 5 )
        {
            r = 450.0f;
        }
        else if ( s < 9 )
        {
            r = 500.0f;
        }
        else if ( s < 13 )
        {
            r = 600.0f;
        }
        else
        {
            r = 700.0f;
        }
        d = DEG2RAD( pillarDegTbl[s - 1] );
        ccTransPosW2P( pp, m_sp );
        pp[0] += r * cosf( d );
        pp[1] += r * sinf( d );
        sceVu0CopyVector( eff->m_sp, pp );
        ccTransPosP2W( pp, pp );
        sceVu0CopyVector( eff->m_pos, pp );
        sceVu0CopyVector( eff->m_sp, pp );
        ccVu0ZeroVector( rr );
        rr[2] = DEG2RAD( (short)( RAD2DEG( d ) + 32767 + 16385 ) );
        sceVu0CopyVector( eff->m_dirc, rr );
        if ( ccEffectElementManager::Instance()->Entry( eff ) == false )
        {
            delete eff;
            eff = 0;
        }
    }
    return eff;
}

/*
================
ccTreeUpheavalMngrElement::_SetupLevel3
================
*/
void ccTreeUpheavalMngrElement::_SetupLevel3()
{
    // TODO
}

/*
================
ccTreeUpheavalMngrElement::_SetupLevel4
================
*/
void ccTreeUpheavalMngrElement::_SetupLevel4()
{
    ccStream *ccsc;
    ccAnimateObject *animate;
    float gpos[4];
    ccParticleGeneratorParam *gen;
    ccParticleForceFieldParam *ff;
    ccParticleGenerator *gp;

    ccsc = ccStream::GetCCSAdrs( "particle" );
    animate = &m_treeAnimate;
    m_bigTree = new ccClump;
    m_bigTree->Init( (ccClumpChunk *)ccsc->GetChunk( "CMP_x407_1" ) );
    m_bigTree->SetShadowSw( 0 );
    animate->SetFade( 0.0f, 1.0f, 15.0f );
    animate->SetScaleAnm( 0.0f, 5.0f, 15.0f );
    sceVu0CopyVector( animate->m_pos, m_pos );
    ccVu0ClearVector( m_treeOffset );
    m_anmRoots = new ccAnm;
    m_anmRoots->SetAnm( ccsc, "ANM_x403", 0 );
    sceVu0CopyVector( gpos, m_pos );
    gpos[2] += 400.0f;
    gen = &effElementGeneratorTbl[7];
    ff = &effElementFFTbl[15];
    gp = new ccParticleGenerator( gen, ff, 0, 0, 0 );
    ccSetGeneratorPos( gp, gpos );
    m_gpLeaf = gp;
    startParticleGenerator( gp );
    gp->SetPause( 1 );
}

/*
================
ccSoilUpheavalMngrElement::~ccSoilUpheavalMngrElement
================
*/
ccSoilUpheavalMngrElement::~ccSoilUpheavalMngrElement()
{
}

/*
================
ccSoilUpheavalMngrElement::Main
================
*/
void ccSoilUpheavalMngrElement::Main()
{
    if ( ccSkillEntryCheck( m_skillPtr ) )
    {
        sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    }
    if ( m_level == 3 )
    {
        _Level3();
    }
    else
    {
        _Level4();
    }
}

/*
================
ccSoilUpheavalMngrElement::_Level3
================
*/
void ccSoilUpheavalMngrElement::_Level3()
{
    int level;
    int count;
    int s;

    level = m_level; // the debug info records it; nothing reads it
    count = m_count++;
    if ( count == 35 || count == 37 || count == 39 || count == 41 )
    {
        ccEffectElement *elm;

        s = ( count - 35 ) / 2 + 1;
        elm = _Entry( s );
        if ( elm )
        {
            elm->SetScale( 2.0f );
        }
    }
    else if ( count == 55 || count == 57 || count == 59 || count == 61 )
    {
        ccEffectElement *elm;

        s = ( count - 55 ) / 2 + 5;
        elm = _Entry( s );
        if ( elm )
        {
            elm->SetScale( 2.0f );
        }
    }
    else if ( count == 75 || count == 77 || count == 79 || count == 81 )
    {
        ccEffectElement *elm;

        s = ( count - 75 ) / 2 + 9;
        elm = _Entry( s );
        if ( elm )
        {
            elm->SetScale( 2.0f );
        }
    }
    if ( count == 49 || count == 69 || count == 89 )
    {
        if ( ccSkillEntryCheck( m_skillPtr ) )
        {
            ccSkillElementDamage( m_skillPtr );
        }
        ccSeOn3DNote( 0x38, m_tPos, 0x43 );
        if ( checkCameraShakeRange( m_tPos ) )
        {
            cameraShake( 0, 2, 10, 0 );
        }
    }
    else if ( count == 111 )
    {
        m_delFlag = 1;
    }
}

/*
================
ccSoilUpheavalMngrElement::_Level4
================
*/
void ccSoilUpheavalMngrElement::_Level4()
{
    int level;
    int count;
    int s;

    level = m_level; // the debug info records it; nothing reads it
    count = m_count++;
    if ( count == 35 || count == 37 || count == 39 || count == 41 )
    {
        s = ( count - 35 ) / 2 + 1;
        _Entry( s );
    }
    else if ( count == 55 || count == 57 || count == 59 || count == 61 )
    {
        s = ( count - 55 ) / 2 + 5;
        _Entry( s );
    }
    else if ( count == 75 || count == 77 || count == 79 || count == 81 )
    {
        s = ( count - 75 ) / 2 + 9;
        _Entry( s );
    }
    else if ( count == 95 || count == 97 || count == 99 || count == 101 )
    {
        s = ( count - 95 ) / 2 + 13;
        _Entry( s );
    }
    if ( count == 49 || count == 69 || count == 89 || count == 109 )
    {
        if ( ccSkillEntryCheck( m_skillPtr ) )
        {
            ccSkillElementDamage( m_skillPtr );
        }
        ccSeOn3DNote( 0x38, m_tPos, 0x43 );
        if ( checkCameraShakeRange( m_tPos ) )
        {
            cameraShake( 0, 2, 10, 0 );
        }
    }
    else if ( count == 131 )
    {
        m_delFlag = 1;
    }
}

/*
================
ccSoilUpheavalMngrElement::_Entry
================
*/
ccEffectElement *ccSoilUpheavalMngrElement::_Entry( int s )
{
    ccEffectElement *eff;
    float d;
    float r;
    float sc;
    float pp[4];
    float rr[4];
    short pillarDegTbl[16] = { 0x0000, (short)0x8000, 0x4000, (short)0xc000, 0x6000, (short)0xe000, 0x2000, (short)0xa000, (short)0xc000, 0x4000, 0x0000, (short)0x8000, 0x2000, (short)0xa000, 0x6000, (short)0xe000 };

    eff = new ccSoilUpheavalElement( -1 );
    if ( eff )
    {
        eff->m_life = 80;
        if ( s < 5 )
        {
            r = 250.0f;
            sc = 1.0f;
        }
        else if ( s < 9 )
        {
            r = 300.0f;
            sc = 2.0f;
        }
        else if ( s < 13 )
        {
            r = 400.0f;
            sc = 3.0f;
        }
        else
        {
            r = 500.0f;
            sc = 3.5f;
        }
        d = DEG2RAD( pillarDegTbl[s - 1] );
        ccTransPosW2P( pp, m_sp );
        pp[0] += r * cosf( d );
        pp[1] += r * sinf( d );
        ccTransPosP2W( pp, pp );
        sceVu0CopyVector( eff->m_pos, pp );
        sceVu0CopyVector( eff->m_sp, pp );
        eff->SetScale( sc );
        ccVu0ZeroVector( rr );
        rr[2] = DEG2RAD( (short)( RAD2DEG( d ) + 32767 + 16385 ) );
        sceVu0CopyVector( eff->m_dirc, rr );
        if ( ccEffectElementManager::Instance()->Entry( eff ) == false )
        {
            delete eff;
            eff = 0;
        }
    }
    return eff;
}

/*
================
ccFireSummonElement::ccFireSummonElement
================
*/
ccFireSummonElement::ccFireSummonElement( ccSkill *skillPtr, int level )
{
    ccEffectElement *elm;
    float tpos[4];
    int levelCount[4] = { 1, 2, 4, 16 };
    float spP[4];
    float sp[4];
    float offset[4];
    float mat[4][4];
    float tposP[4];
    int i;
    float dirc[4];

    sceVu0CopyVector( tpos, skillPtr->tPos );
    m_level = level;
    m_target = skillPtr->target;
    m_skillPtr = skillPtr;
    sceVu0CopyVector( m_pos, tpos );
    m_elmNum = levelCount[level - 1];
    m_elements = new ELEMENT_T[m_elmNum];
    sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    ccTransPosW2P( tposP, tpos );
    tposP[2] += 280.0f;
    for ( i = 0; i < m_elmNum; i++ )
    {
        m_elements[i].elm = new ccExplodeElement( 16 );
        elm = m_elements[i].elm;
        if ( m_level == 1 )
        {
            sceVu0CopyVector( sp, tpos );
            sceVu0CopyVector( spP, tposP );
        }
        else
        {
            ccVu0ClearVector( offset );
            offset[0] = 100.0 + fabs( ccRandF( 500.0f ) );
            sceVu0UnitMatrix( mat );
            sceVu0RotMatrixY( mat, mat, ccRandF( PI ) );
            sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
            sceVu0ApplyMatrix( offset, mat, offset );
            sceVu0AddVector( spP, tposP, offset );
            ccTransPosP2W( sp, spP );
        }
        sceVu0CopyVector( elm->m_pos, sp );
        sceVu0CopyVector( elm->m_sp, sp );
        m_elements[i].interval = i * 5 / 2 + 1;
        ccVu0ClearVector( dirc );
        dirc[1] = ccRandF( PI );
        dirc[2] = ccRandF( PI );
        effSummonRingElement( sp, dirc, 162 );
    }
}

/*
================
ccFireSummonElement::~ccFireSummonElement
================
*/
ccFireSummonElement::~ccFireSummonElement()
{
    int i;

    for ( i = 0; i < m_elmNum; i++ )
    {
        delete m_elements[i].elm;
    }
    if ( m_elmNum == 1 )
    {
        delete m_elements;
    }
    else
    {
        delete[] m_elements;
    }
}

/*
================
ccFireSummonElement::Main
================
*/
void ccFireSummonElement::Main()
{
    ELEMENT_T *elements;
    int allEnd;
    int i;

    elements = m_elements;
    allEnd = 1;
    for ( i = 0; i < m_elmNum; i++ )
    {
        if ( !elements->elm->m_delFlag )
        {
            if ( --elements->interval <= 0 )
            {
                if ( elements->interval == 0 )
                {
                    ccElementShock( elements->elm->m_pos, 16 );
                    ccSeOn3D( 35, elements->elm->m_pos );
                    if ( checkCameraShakeRange( m_tPos ) )
                    {
                        ccMenu->menuNoiz->SetNoizBs( 20 );
                        cameraShake( 2, 2, 20, 2 );
                    }
                    if ( i == 0 && ccSkillEntryCheck( m_skillPtr ) )
                    {
                        ccSkillElementDamage( m_skillPtr );
                    }
                }
                elements->elm->Main();
            }
            allEnd = 0;
        }
        elements++;
    }
    if ( allEnd )
    {
        m_delFlag = 1;
    }
}

/*
================
ccWaterSummonsElement::ccWaterSummonsElement
================
*/
ccWaterSummonsElement::ccWaterSummonsElement( ccSkill *skillPtr, int level )
{
    int levelCount[4] = { 1, 2, 4, 16 };
    float tpos[4];
    float tposP[4];
    float sp[4];
    float spP[4];
    float offset[4];
    float mat[4][4];

    sceVu0CopyVector( tpos, skillPtr->tPos );
    ccTransPosW2P( tposP, tpos );
    m_target = skillPtr->target;
    m_skillPtr = skillPtr;
    m_level = level;
    m_elmNum = levelCount[level - 1];
    m_elements = 0;
    m_iceFall = 0;
    sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    sceVu0CopyVector( spP, tposP );
    spP[2] += 280.0f;
    ccTransPosP2W( sp, spP );
    sceVu0CopyVector( m_pos, sp );
    sceVu0CopyVector( m_sp, sp );
    if ( level == 3 )
    {
        int i;
        float dirc[4];

        m_iceFall = new ccFallElement( skillPtr, 8, 4 );
        for ( i = 0; i < m_elmNum; i++ )
        {
            ccVu0ClearVector( dirc );
            dirc[1] = ccRandF( PI );
            dirc[2] = ccRandF( PI );
            effSummonRingElement( sp, dirc, 161 );
        }
    }
    else
    {
        ccEffectElement *elm;
        ELEMENT_T *elements;
        int i;
        float dirc[4];

        m_elements = new ELEMENT_T[m_elmNum];
        elements = m_elements;
        for ( i = 0; i < m_elmNum; i++ )
        {
            elm = &elements[i].elm;
            ccVu0ClearVector( offset );
            offset[0] = ccRandF( 500.0f ) + 100.0f;
            sceVu0UnitMatrix( mat );
            sceVu0RotMatrixY( mat, mat, ccRandF( PI ) );
            sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
            sceVu0ApplyMatrix( offset, mat, offset );
            sceVu0AddVector( offset, spP, offset );
            ccTransPosP2W( offset, offset );
            sceVu0CopyVector( elm->m_pos, offset );
            sceVu0CopyVector( elm->m_sp, offset );
            elm->SetScale( 10.0f );
            elements[i].interval = i * 5 / 2 + 1;
            ccVu0ClearVector( dirc );
            dirc[1] = ccRandF( PI );
            dirc[2] = ccRandF( PI );
            effSummonRingElement( sp, dirc, 161 );
        }
    }
}

/*
================
ccWaterSummonsElement::~ccWaterSummonsElement
================
*/
ccWaterSummonsElement::~ccWaterSummonsElement()
{
    if ( m_elements )
    {
        delete[] m_elements;
    }
    if ( m_iceFall )
    {
        delete m_iceFall;
    }
}

/*
================
ccWaterSummonsElement::Main
================
*/
void ccWaterSummonsElement::Main()
{
    if ( ccSkillEntryCheck( m_skillPtr ) )
    {
        sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    }
    if ( m_level == 3 )
    {
        Level3();
    }
    else
    {
        Level4();
    }
}

/*
================
ccWaterSummonsElement::Level3
================
*/
void ccWaterSummonsElement::Level3()
{
    m_iceFall->Main();
    if ( m_iceFall->m_delFlag )
    {
        if ( ccSkillEntryCheck( m_skillPtr ) )
        {
            ccSkillElementDamage( m_skillPtr );
        }
        m_delFlag = 1;
    }
}

/*
================
ccWaterSummonsElement::Level4
================
*/
void ccWaterSummonsElement::Level4()
{
    ccEffectElement *elm;
    ELEMENT_T *elements;
    int allEnd;
    float r[4];
    float v = 0.0f;    // the debug info records it and nothing reads it
    int elmNum;
    int level = 0;     // the debug info records it and nothing reads it
    int i;

    elements = m_elements;
    allEnd = 1;
    elmNum = m_elmNum;
    for ( i = 0; i < elmNum; i++ )
    {
        elm = &elements->elm;
        if ( !elm->m_delFlag )
        {
            if ( --elements->interval <= 0 )
            {
                if ( elements->interval == 0 )
                {
                    ccVu0ClearVector( r );
                    r[0] = DEG2RAD( -16384 );
                    r[2] = ccRandF( PI );
                    effRadiateSomething2( elm->m_pos, r, 45.0f, 8, 10 );
                    effSummonRingElement( elm->m_pos, r, 161 );
                    if ( ( i & 3 ) == 0 )
                    {
                        ccSeOn3D( 35, m_tPos );
                        ccSeOn3DNote( 66, m_tPos, 52 );
                    }
                    if ( i & 1 )
                    {
                        ccElementShock( elm->m_pos, 8 );
                    }
                    if ( i == 0 && ccSkillEntryCheck( m_skillPtr ) )
                    {
                        ccSkillElementDamage( m_skillPtr );
                    }
                }
                elm->Main();
            }
            allEnd = 0;
        }
        elements++;
    }
    if ( allEnd )
    {
        m_delFlag = 1;
    }
}

/*
================
ccThunderSummonsElement::ccThunderSummonsElement
================
*/
ccThunderSummonsElement::ccThunderSummonsElement( ccSkill *skillPtr, int level )
{
    ccStream *ccsc = ccStream::GetCCSAdrs( "particle" );    // the debug info records it; nothing reads it
    int levelCount[4] = { 1, 2, 8, 16 };
    float tpos[4];
    float tposP[4];
    float sp[4];
    float spP[4];
    float basePosP[4];

    sceVu0CopyVector( tpos, skillPtr->tPos );
    ccTransPosW2P( tposP, tpos );
    sceVu0CopyVector( spP, tposP );
    spP[2] += 280.0f;
    ccTransPosP2W( sp, spP );
    sceVu0CopyVector( m_pos, sp );
    sceVu0CopyVector( m_sp, sp );
    sceVu0CopyVector( m_basePos, sp );
    sceVu0CopyVector( basePosP, spP );
    m_skillPtr = skillPtr;
    m_target = skillPtr->target;
    m_level = level;
    sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    m_shockSEOne = 0;
    _Init();
}

/*
================
ccThunderSummonsElement::~ccThunderSummonsElement
================
*/
ccThunderSummonsElement::~ccThunderSummonsElement()
{
}

/*
================
ccThunderSummonsElement::_EntryThunder
================
*/
void ccThunderSummonsElement::_EntryThunder( int num )
{
    float sp[4];
    float ep[4];
    float spP[4];
    float epP[4];
    float offset[4];
    float mat[4][4];
    ccThunderElement *eff;
    float radius;
    int index;
    S_THUNDER_T *smallTbl;
    int i;
    int n;

    smallTbl = m_smallThunderTbl;
    for ( n = 0; n < num; n++ )
    {
        index = -1;
        for ( i = 0; i < 16; i++ )
        {
            if ( !smallTbl[i].thunder )
            {
                index = i;
                break;
            }
        }
        if ( index == -1 )
        {
            break;
        }
        eff = new ccThunderElement;
        sceVu0CopyVector( ep, m_tPos );
        ccTransPosW2P( epP, ep );
        ccTransPosW2P( spP, m_basePos );
        spP[2] += 2000.0f;
        radius = abs( (int)ccRandF( 500.0f ) );
        ccVu0ClearVector( offset );
        offset[0] = radius;
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( epP, epP, offset );
        ccTransPosP2W( ep, epP );
        sceVu0CopyVector( spP, epP );
        spP[2] += 2000.0f;
        ccTransPosP2W( sp, spP );
        sceVu0CopyVector( eff->m_pos, sp );
        sceVu0CopyVector( eff->m_sp, sp );
        sceVu0CopyVector( eff->m_ep, ep );
        eff->m_anmIndex = 18;
        if ( !ccEffectElementManager::Instance()->Entry( eff ) )
        {
            delete eff;
            break;
        }
        smallTbl[index].thunder = eff;
        smallTbl[index].status = 0;
    }
    effSkillBreakSE( m_tPos, 64 );
    ccSeOn3D( 41, m_tPos );
}

/*
================
ccThunderSummonsElement::_Init
================
*/
void ccThunderSummonsElement::_Init()
{
    ccThunderElement *eff;
    THUNDER_T *thunder;
    float offset[4];
    float sp[4];
    float spP[4];
    float ep[4];
    float epP[4];
    float mat[4][4];
    float rot;

    memset( m_smallThunderTbl, 0, sizeof( m_smallThunderTbl ) );
    thunder = m_thunderTbl;
    for ( int i = 0; i < 6; i++ )
    {
        eff = &thunder[i].elm;
        sceVu0CopyVector( ep, m_tPos );
        ccTransPosW2P( epP, ep );
        ccTransPosW2P( spP, m_basePos );
        spP[2] += 2000.0f;
        ccVu0ClearVector( offset );
        offset[0] = abs( (int)ccRandF( 100.0f ) );
        sceVu0UnitMatrix( mat );
        rot = ccRandF( PI );
        sceVu0RotMatrixZ( mat, mat, rot );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( spP, spP, offset );
        ccTransPosP2W( sp, spP );
        ccVu0ClearVector( offset );
        offset[0] = abs( (int)ccRandF( 100.0f ) );
        sceVu0UnitMatrix( mat );
        rot = ccRandF( PI );
        sceVu0RotMatrixZ( mat, mat, rot );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( epP, epP, offset );
        ccTransPosP2W( ep, epP );
        sceVu0CopyVector( eff->m_pos, sp );
        sceVu0CopyVector( eff->m_sp, sp );
        sceVu0CopyVector( eff->m_ep, ep );
        thunder[i].status = 0;
    }

    int levelCnt[4] = { 1, 2, 8, 16 };

    for ( int i = 0; i < levelCnt[m_level - 1]; i++ )
    {
        float dirc[4];

        ccVu0ClearVector( dirc );
        dirc[1] = ccRandF( PI );
        dirc[2] = ccRandF( PI );
        effSummonRingElement( m_basePos, dirc, 163 );
    }
    m_thunderTbl[0].elm.SetScale( 5.0f );
}

/*
================
ccThunderSummonsElement::Main
================
*/
void ccThunderSummonsElement::Main()
{
    int allEnd;
    int shockOn;

    allEnd = 1;
    if ( ccSkillEntryCheck( m_skillPtr ) )
    {
        sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    }
    switch ( m_level )
    {
    case 3:
    {
        ccThunderElement *thunder;
        THUNDER_T *tbl;

        tbl = m_thunderTbl;
        for ( int i = 0; i < 6; i++ )
        {
            thunder = &tbl->elm;
            if ( !thunder->m_delFlag )
            {
                thunder->Main();
                allEnd = 0;
                switch ( tbl->status )
                {
                case 0:
                    if ( thunder->m_status[0] )
                    {
                        tbl->status++;
                        if ( i == 5 )
                        {
                            effThunderShock( thunder->m_ep, 0 );
                        }
                        if ( checkCameraShakeRange( thunder->m_ep ) )
                        {
                            shockOn = m_shockSEOne;
                            if ( !shockOn )
                            {
                                m_shockSEOne = 1;
                                ccSeOn3DNote( 56, m_tPos, 72 );
                                ccSeOn3D( 35, m_tPos );
                                effSkillBreakSE( m_tPos, 64 );
                                ccSeOn3D( 41, m_tPos );
                            }
                            cameraShake( 2, 2, 30, 2 );
                        }
                        if ( i == 0 && ccSkillEntryCheck( m_skillPtr ) )
                        {
                            ccSkillElementDamage( m_skillPtr );
                        }
                        allEnd = 0;
                    }
                    break;
                }
            }
            tbl++;
        }
        if ( allEnd )
        {
            m_delFlag = 1;
        }
        break;
    }
    case 4:
    {
        float basePosP[4];
        ccThunderElement *thunder;
        THUNDER_T *tbl;
        int count;
        S_THUNDER_T *stbl;

        ccTransPosW2P( basePosP, m_basePos );
        switch ( m_proccess )
        {
        case 0:
            tbl = m_thunderTbl;
            count = m_count++;
            if ( count < 60 )
            {
                if ( ( count & 7 ) == 0 )
                {
                    _EntryThunder( 2 );
                }
                stbl = m_smallThunderTbl;
                for ( int i = 0; i < 6; i++ )
                {
                    thunder = stbl->thunder;
                    if ( thunder )
                    {
                        if ( stbl->status == 0 && thunder->m_status[0] )
                        {
                            float v[4];

                            ccVu0ClearVector( v );
                            effExplode3( thunder->m_ep, v, 2.0f, 2 );
                            effSummonRingElement( thunder->m_ep, m_dirc, 195 );
                            stbl->status++;
                        }
                        else if ( thunder->m_delFlag )
                        {
                            stbl->thunder = 0;
                        }
                    }
                    stbl++;
                }
            }
            else
            {
                for ( int i = 0; i < 6; i++ )
                {
                    thunder = &tbl->elm;
                    if ( !thunder->m_delFlag )
                    {
                        thunder->Main();
                        allEnd = 0;
                        switch ( tbl->status )
                        {
                        case 0:
                            if ( thunder->m_status[0] )
                            {
                                tbl->status++;
                                if ( i == 5 )
                                {
                                    effThunderShock( thunder->m_ep, 0 );
                                    if ( ccSkillEntryCheck( m_skillPtr ) )
                                    {
                                        ccSkillElementDamage( m_skillPtr );
                                    }
                                }
                                if ( checkCameraShakeRange( thunder->m_ep ) )
                                {
                                    shockOn = m_shockSEOne;
                                    if ( !shockOn )
                                    {
                                        m_shockSEOne = 1;
                                        ccSeOn3DNote( 56, m_tPos, 72 );
                                        ccSeOn3D( 35, m_tPos );
                                        effSkillBreakSE( m_tPos, 64 );
                                        ccSeOn3D( 41, m_tPos );
                                    }
                                    cameraShake( 2, 2, 30, 2 );
                                }
                                allEnd = 0;
                            }
                            break;
                        }
                    }
                    tbl++;
                }
                if ( allEnd )
                {
                    m_delFlag = 1;
                }
            }
            break;
        }
        break;
    }
    }
}

/*
================
ccDarkSummonsElement::ccDarkSummonsElement
================
*/
ccDarkSummonsElement::ccDarkSummonsElement( ccSkill *skillPtr, int level )
{
    ccStream *ccsc = ccStream::GetCCSAdrs( "particle" );    // the debug info records it; nothing reads it
    float tpos[4];
    float tposP[4];
    float pos[4];
    float posP[4];

    sceVu0CopyVector( tpos, skillPtr->tPos );
    ccTransPosW2P( tposP, tpos );
    m_skillPtr = skillPtr;
    m_target = skillPtr->target;
    m_level = level;
    sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    sceVu0CopyVector( posP, tposP );
    posP[2] += 580.0f;
    ccTransPosP2W( pos, posP );
    sceVu0CopyVector( m_pos, pos );
    sceVu0CopyVector( m_sp, pos );
    sceVu0CopyVector( m_ep, tpos );
    m_darkBall = new ccDarkBallElement;
    m_darkBall->SetScale( 50.0f );
    sceVu0CopyVector( m_darkBall->m_pos, pos );
    m_ballTbl = 0;
    m_elements = 0;
    switch ( level )
    {
    case 3:
    {
        ELEMENT_T *elements;

        m_elements = new ELEMENT_T[32];
        elements = m_elements;
        for ( int i = 0; i < 32; i++ )
        {
            elements[i].elm.SetScale( 2.0f );
            elements[i].status = 0;
        }
        break;
    }
    case 4:
    {
        BALL_T *ball;

        m_ballTbl = new BALL_T[4];
        ball = m_ballTbl;
        for ( int i = 0; i < 4; i++ )
        {
            ball[i].elm.Init( m_pos, 8 );
            if ( ball[i].elm.m_gpBall )
            {
                ball[i].elm.m_gpBall->SetPause( 1 );
            }
            ball[i].status = 0;
            ball[i].splineTime = 0.0f;
            ball[i].addTime = 0.04f + ccRandF( 0.01f );
            ball[i].timeMode = 0;
            sceVu0CopyVector( ball->spP, posP );
            sceVu0CopyVector( ball->epP, posP );
        }
        break;
    }
    }

    int ringNum;

    ringNum = 16;
    for ( int i = 0; i < ringNum; i++ )
    {
        float dirc[4];

        ccVu0ClearVector( dirc );
        dirc[1] = ccRandF( PI );
        dirc[2] = ccRandF( PI );
        effSummonRingElement( m_pos, dirc, 165 );
    }
    m_batGenerateSE = 0;
    m_batShockSE = 0;
    m_smokeGenerateSEOne = 0;
}

/*
================
ccDarkSummonsElement::~ccDarkSummonsElement
================
*/
ccDarkSummonsElement::~ccDarkSummonsElement()
{
    delete m_darkBall;
    if ( m_ballTbl )
    {
        delete[] m_ballTbl;
    }
    if ( m_elements )
    {
        delete[] m_elements;
    }
}

/*
================
ccDarkSummonsElement::CalcSplinePoint
================
*/
void ccDarkSummonsElement::CalcSplinePoint( ccDarkSummonsElement::BALL_T *ball )
{
    ccTransPosP2W( ball->cpP, ball->cpP );
    ccTransPosW2P( ball->spP, ball->cpP );

    float radTbl[3] = { 0.0f, PI * 2.0f / 3.0f, -PI * 2.0f / 3.0f };
    int index;
    float r;
    float o;

    index = abs( ccRand() ) % 3;
    switch ( ball->timeMode )
    {
    case 0:
        ccTransPosW2P( ball->cpP, m_tPos );
        ball->cpP[0] += 300.0f * cosf( radTbl[index] );
        ball->cpP[1] += 300.0f * sinf( radTbl[index] );
        break;
    default:
        ccTransPosW2P( ball->cpP, m_pos );
        o = ccRandF( 200.0f );
        r = 300.0f;
        if ( o < 0.0f )
        {
            r *= -1.0f;
        }
        ball->cpP[0] += o + r;
        o = ccRandF( 200.0f );
        r = 300.0f;
        if ( o < 0.0f )
        {
            r *= -1.0f;
        }
        ball->cpP[1] += o + r;
        ball->cpP[2] += ccRandF( 200.0f );
        ball->cpP[3] = 1.0f;
        break;
    }
}

/*
================
ccDarkSummonsElement::Main
================
*/
void ccDarkSummonsElement::Main()
{
    ELEMENT_T *elements;
    ccEffectElement *elm = 0;    // the debug info records it and nothing reads it
    int allEnd;

    elements = m_elements;
    allEnd = 1;
    if ( ccSkillEntryCheck( m_skillPtr ) )
    {
        sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    }
    switch ( m_level )
    {
    case 3:
    {
        float npos[4];
        float posP[4];
        float nposP[4];
        float epP[4];
        float dirc[4];
        int i;

        for ( i = 0; i < 32; i++ )
        {
            if ( elements->status == 1 )
            {
                elements->elm.Main();
                ccBezierPointP( nposP, elements->spP, elements->cpP[0], elements->cpP[1], elements->epP,
                                elements->splineTime );
                ccTransPosP2W( npos, nposP );
                ccTransPosW2P( posP, elements->elm.m_pos );
                sceVu0CopyVector( epP, elements->epP );
                if ( elements->splineTime >= 1.0f )
                {
                    elements->status = 2;
                    effSummonRingElement( elements->elm.m_pos, elements->elm.m_dirc, 194 );
                    if ( !m_batShockSE )
                    {
                        ccSeOn3DNote( 187, m_tPos, 72 );
                        m_batShockSE = 1;
                        m_proccess = m_count;
                    }
                    if ( !( i & 3 ) )
                    {
                        ccSeOn3DNote( 170, m_tPos, 52 );
                    }
                }
                elements->splineTime += 0.03f;
                ccVu0ClearVector( dirc );
                dirc[1] = atan2f( posP[2] - nposP[2], ccGetDist( posP, nposP ) );
                dirc[2] = ccGetDirc( posP, nposP );
                sceVu0CopyVector( elements->elm.m_dirc, dirc );
                sceVu0CopyVector( elements->elm.m_pos, npos );
                allEnd = 0;
            }
            elements++;
        }
        m_darkBall->Main();
        if ( m_count >= 60 )
        {
            if ( allEnd )
            {
                m_delFlag = 1;
                if ( ccSkillEntryCheck( m_skillPtr ) )
                {
                    ccSkillElementDamage( m_skillPtr );
                }
            }
        }
        else if ( !( m_count & 32 ) )
        {
            EntryBat();
        }
        if ( m_batShockSE && m_count - m_proccess == 60 )
        {
            m_batShockSE = 0;
        }
        m_count++;
        break;
    }
    case 4:
    {
        BALL_T *tbl;
        float Btime;
        ccLightBallElement *elm;
        int deleteNum = 0;    // the debug info records it and nothing reads it
        int count;
        float nposP[4];
        int bAllEnd;
        int i;

        tbl = m_ballTbl;
        count = m_count++;
        if ( count < 150 && !( count & 15 ) )
        {
            EntryBall( 1 );
        }
        else if ( count >= 150 )
        {
            bAllEnd = 1;
            for ( int i = 0; i < 4; i++ )
            {
                if ( tbl[i].status )
                {
                    bAllEnd = 0;
                    break;
                }
            }
            if ( bAllEnd )
            {
                m_delFlag = 1;
                if ( ccSkillEntryCheck( m_skillPtr ) )
                {
                    ccSkillElementDamage( m_skillPtr );
                }
            }
        }
        for ( i = 0; i < 4; i++ )
        {
            float spd[4];
            ccEffectElement *eff;

            elm = &tbl->elm;
            Btime = tbl->splineTime;
            if ( !elm->m_delFlag && tbl->status )
            {
                ccBezierPointP( nposP, tbl->spP, tbl->cpP, tbl->cpP, tbl->cpP, Btime );
                ccTransPosP2W( elm->m_pos, nposP );
                if ( tbl->timeMode > 3 )
                {
                    ccVu0ClearVector( spd );
                    eff = effExplode3( elm->m_ep, spd, 1.0f, 4 );
                    if ( eff )
                    {
                        eff->SetScaleAnm( 1.0f, 3.0f, 15.0f );
                    }
                    if ( checkCameraShakeRange( m_tPos ) )
                    {
                        ccMenu->menuNoiz->SetNoizBs( 20 );
                        cameraShake( 2, 2, 20, 2 );
                    }
                    ccSeOn3D( 57, m_tPos );
                    ccSeOn3DNote( 35, m_tPos, 55 );
                    if ( elm->m_gpBall )
                    {
                        elm->m_gpBall->SetPause( 1 );
                    }
                    tbl->status = 0;
                }
                Btime += tbl->addTime;
                if ( Btime >= 1.0f )
                {
                    tbl->timeMode++;
                    Btime = 0.0f;
                    CalcSplinePoint( tbl );
                    if ( tbl->timeMode == 3 )
                    {
                        tbl->addTime *= 2.0f;
                        sceVu0CopyVector( tbl->cpP, tbl->epP );
                    }
                }
                tbl->splineTime = Btime;
            }
            tbl++;
        }
        m_darkBall->Main();
        break;
    }
    }
}

/*
================
ccDarkSummonsElement::EntryBall
================
*/
void ccDarkSummonsElement::EntryBall( int num )
{
    int index;
    BALL_T *ball;
    int create;
    int n;
    int i;
    ccEffectElement *elm;
    float dist;
    float dirc[4];
    float posP[4];
    float tpos[4];
    float tposP[4];
    float r;

    ball = m_ballTbl;
    create = 0;
    for ( n = 0; n < num; n++ )
    {
        index = -1;
        for ( i = 0; i < 4; i++ )
        {
            if ( !ball[i].status )
            {
                index = i;
                break;
            }
        }
        if ( index == -1 )
        {
            break;
        }
        elm = &ball[index].elm;
        ccTransPosW2P( posP, m_pos );
        ccVu0ClearVector( dirc );
        dirc[1] = -PI / 2.0f;
        dirc[2] = ccRandF( PI );
        dist = abs( (int)ccRandF( 500.0f ) );
        sceVu0CopyVector( elm->m_pos, m_pos );
        sceVu0CopyVector( elm->m_sp, m_pos );
        ccTransPosW2P( ball[index].spP, m_pos );
        sceVu0CopyVector( ball[index].cpP, ball[index].spP );
        r = fabs( ccRandF( 300.0f ) );
        sceVu0CopyVector( tpos, m_ep );
        ccTransPosW2P( tposP, tpos );
        tposP[0] += r * cosf( dirc[2] );
        tposP[1] += r * sinf( dirc[2] );
        ccTransPosP2W( elm->m_ep, tposP );
        sceVu0CopyVector( ball[index].epP, tposP );
        ball[index].status = 1;
        ball[index].splineTime = 0.0f;
        if ( ball[index].elm.m_gpBall )
        {
            ball[index].elm.m_gpBall->SetPause( 0 );
        }
        ball[index].timeMode = 0;
        ball[index].splineTime = 0.0f;
        CalcSplinePoint( &ball[index] );
        if ( !m_smokeGenerateSEOne )
        {
            m_smokeGenerateSEOne = 1;
            ccSeOn3DNote( 174, m_tPos, 36 );
        }
        create++;
    }
}

/*
================
ccDarkSummonsElement::EntryBat
================
*/
void ccDarkSummonsElement::EntryBat()
{
    int index;
    ELEMENT_T *elements;
    int i;
    ccEffectElement *elm;
    float offset[4];
    float mat[4][4];
    float dist;
    float dirc[4];
    float posP[4];
    float tpos[4];
    float tposP[4];

    index = -1;
    elements = m_elements;
    for ( i = 0; i < 32; i++ )
    {
        if ( !elements[i].status )
        {
            index = i;
            break;
        }
    }
    if ( index != -1 )
    {
        elm = &elements[index].elm;
        ccTransPosW2P( posP, m_pos );
        ccVu0ClearVector( dirc );
        dirc[1] = abs( (int)ccRandF( PI ) );
        dirc[2] = ccRandF( PI );
        dist = 500.0f + abs( (int)ccRandF( 500.0f ) );
        ccVu0ClearVector( offset );
        offset[0] = dist;
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrix( mat, mat, dirc );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( elements[index].cpP[0], posP, offset );
        ccVu0ClearVector( offset );
        offset[0] = dist;
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixZ( mat, mat, dirc[2] );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( elements[index].cpP[1], posP, offset );
        sceVu0CopyVector( tpos, m_ep );
        ccTransPosW2P( tposP, tpos );
        sceVu0CopyVector( elm->m_pos, m_pos );
        sceVu0CopyVector( elm->m_sp, m_pos );
        sceVu0CopyVector( elm->m_ep, tpos );
        elm->SetScale( 3.0f );
        sceVu0CopyVector( elements[index].spP, posP );
        sceVu0CopyVector( elements[index].epP, tposP );
        elements[index].status = 1;
        elements[index].splineTime = 0.0f;
        if ( !m_batGenerateSE )
        {
            m_batGenerateSE = 1;
            ccSeOn3D( 63, m_tPos );
        }
    }
    else
    {
        m_batGenerateSE = 0;
        m_batShockSE = 0;
    }
}

/*
================
ccSoilSummonsElement::ccSoilSummonsElement
================
*/
ccSoilSummonsElement::ccSoilSummonsElement( ccSkill *skillPtr, int level )
{
    ELEMENT_T *elements;
    ccEffectElement *elm;
    float tpos[4];
    float tposP[4];
    float offset[4];
    float mat[4][4];
    float sp[4];
    float spP[4];
    float basePosP[4];
    float basePos[4];
    float dirc[4];
    int levelCount[4] = { 0, 0, 16, 32 };
    int i;

    m_skillPtr = skillPtr;
    m_target = skillPtr->target;
    m_level = level;
    sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    sceVu0CopyVector( tpos, skillPtr->tPos );
    ccTransPosW2P( tposP, tpos );
    sceVu0CopyVector( basePosP, tposP );
    basePosP[2] += 180.0f;
    ccTransPosP2W( basePos, basePosP );
    sceVu0CopyVector( m_pos, basePos );
    sceVu0CopyVector( m_sp, basePos );
    m_elements = 0;
    m_elmNum = levelCount[level - 1];
    m_elements = new ELEMENT_T[m_elmNum];
    elements = m_elements;
    for ( i = 0; i < m_elmNum; i++ )
    {
        ccVu0ClearVector( offset );
        offset[0] = 1000.0 + fabs( ccRandF( 500.0f ) );
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixY( mat, mat, -1.0 * fabs( ccRandF( PI ) ) );
        sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( spP, basePosP, offset );
        ccTransPosP2W( sp, spP );
        elm = &elements[i].elm;
        sceVu0CopyVector( elm->m_pos, sp );
        sceVu0CopyVector( elm->m_sp, sp );
        sceVu0CopyVector( elm->m_ep, basePos );
        elm->SetFade( 0.0f, 1.0f, 15.0f );
        elm->SetScale( 3.0f );
        elm->m_speed[0] = elm->m_speed[1] = elm->m_speed[2] = 50.0f;
        elements[i].status = 0;
        elements[i].interval = i / 2 * 5;
        ccVu0ClearVector( dirc );
        dirc[1] = ccRandF( PI );
        dirc[2] = ccRandF( PI );
        effSummonRingElement( basePos, dirc, 167 );
    }
}

/*
================
ccSoilSummonsElement::~ccSoilSummonsElement
================
*/
ccSoilSummonsElement::~ccSoilSummonsElement()
{
    delete[] m_elements;
}

/*
================
ccSoilSummonsElement::Main
================
*/
void ccSoilSummonsElement::Main()
{
    ELEMENT_T *elements;
    ccDrawElement *elm;
    float offset[4];
    float posP[4];
    float epP[4];
    float mat[4][4];
    int fadeEnd = 0;     // the debug info records it and nothing reads it
    int scaleEnd = 0;    // the debug info records it and nothing reads it
    int allEnd;
    int i;
    float speed;
    float radY;
    float radZ;
    float spd[4];
    float pos[4];

    elements = m_elements;
    allEnd = 1;
    if ( ccSkillEntryCheck( m_skillPtr ) )
    {
        sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    }
    for ( i = 0; i < m_elmNum; i++ )
    {
        elm = &elements[i].elm;
        if ( !elm->m_delFlag )
        {
            switch ( elements[i].status )
            {
            case 0:
                if ( elements[i].interval-- <= 0 )
                {
                    elements[i].status++;
                }
                break;
            case 1:
                ccTransPosW2P( posP, elm->m_pos );
                ccTransPosW2P( epP, elm->m_ep );
                radY = atan2f( posP[2] - epP[2], ccGetDist( posP, epP ) );
                radZ = ccGetDirc( posP, epP );
                speed = elm->m_speed[0];
                ccVu0ClearVector( offset );
                offset[0] = speed;
                sceVu0UnitMatrix( mat );
                sceVu0RotMatrixY( mat, mat, radY );
                sceVu0RotMatrixZ( mat, mat, radZ );
                sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
                sceVu0ApplyMatrix( offset, mat, offset );
                sceVu0AddVector( posP, posP, offset );
                ccTransPosP2W( elm->m_pos, posP );
                elm->m_dirc[1] = radY;
                elm->m_dirc[2] = radZ;
                if ( ccGetDist3D( posP, epP ) <= speed + 10.0f )
                {
                    effSummonRingElement( elm->m_pos, elm->m_dirc, 196 );
                    if ( m_level == 4 )
                    {
                        ccVu0ClearVector( spd );
                        sceVu0CopyVector( pos, elm->m_pos );
                        pos[0] += ccRandF( 100.0f );
                        pos[1] += ccRandF( 100.0f );
                        pos[2] += ccRandF( 100.0f );
                        effExplode3( pos, spd, 1.0f, 5 );
                    }
                    if ( checkCameraShakeRange( m_tPos ) )
                    {
                        ccMenu->menuNoiz->SetNoizBs( 20 );
                        cameraShake( 2, 2, 20, 2 );
                    }
                    effRadiateSomething( elm->m_pos, elm->m_dirc, 45.0f, 4, 4 );
                    if ( i == 0 && ccSkillEntryCheck( m_skillPtr ) )
                    {
                        ccSkillElementDamage( m_skillPtr );
                    }
                    ccSeOn3D( 65, elm->m_pos );
                    elm->m_delFlag = 1;
                }
                speed += 1.0f;
                if ( speed >= 100.0f )
                {
                    speed = 100.0f;
                }
                elm->m_speed[0] = elm->m_speed[1] = elm->m_speed[2] = speed;
                elm->AnimateFade();
                elm->Main();
                break;
            }
            allEnd = 0;
        }
    }
    if ( allEnd )
    {
        m_delFlag = 1;
    }
}

/*
================
ccTreeSummonsElement::ccTreeSummonsElement
================
*/
ccTreeSummonsElement::ccTreeSummonsElement( ccSkill *skillPtr, int level )
{
    ccStream *ccsc = ccStream::GetCCSAdrs( "particle" );
    float tpos[4];
    float tposP[4];

    sceVu0CopyVector( tpos, skillPtr->tPos );
    ccTransPosW2P( tposP, tpos );
    m_skillPtr = skillPtr;
    m_target = skillPtr->target;
    m_level = level;
    sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    ccGetGroundPos( m_pos, tpos, 1000.0f );
    sceVu0CopyVector( m_sp, m_pos );
    m_anmRoots = new ccAnm;
    m_anmRoots->SetAnm( ccsc, "ANM_x403", 0 );
    m_cmpTree = new ccClump( ccsc, "CMP_x401b_1" );
    SetFade( 0.0f, 1.0f, 15.0f );
    SetScaleAnm( 0.0f, 3.0f, 15.0f );

    float dirc[4];
    int ringNum[4] = { 0, 0, 8, 16 };

    for ( int i = 0; i < ringNum[level - 1]; i++ )
    {
        ccVu0ClearVector( dirc );
        dirc[1] = ccRandF( PI );
        dirc[2] = ccRandF( PI );
        effSummonRingElement( m_pos, dirc, 164 );
    }

    float gpos[4];
    ccParticleGenerator *gp;
    ccParticleGeneratorParam *gen;
    ccParticleForceFieldParam *ff;

    sceVu0CopyVector( gpos, m_pos );
    gpos[2] += 400.0f;
    gen = &effElementGeneratorTbl[7];
    ff = &effElementFFTbl[15];
    gp = new ccParticleGenerator( gen, ff, 0, 0, 0 );
    ccSetGeneratorPos( gp, gpos );
    m_gpLeaf = gp;
    startParticleGenerator( gp );
    m_needleTbl = 0;
    if ( m_level == 4 )
    {
        NEEDLE_T *needle;
        float spP[4];
        float epP[4];
        float sp[4];
        float ep[4];
        float offset[4];
        float mat[4][4];
        float cpP[4];

        sceVu0CopyVector( spP, tposP );
        spP[2] += 500.0f;
        ccTransPosP2W( sp, spP );
        sceVu0CopyVector( epP, tposP );
        epP[2] += 90.0f;
        ccTransPosP2W( ep, epP );
        m_needleTbl = new NEEDLE_T[32];
        needle = m_needleTbl;
        ccEffectElement *elm;

        for ( int i = 0; i < 32; i++ )
        {
            elm = &needle[i].elm;
            ccVu0ClearVector( offset );
            offset[2] = 500.0 + fabs( ccRandF( 500.0f ) );
            sceVu0AddVector( cpP, spP, offset );
            ccTransPosP2W( needle[i].cp[0], cpP );
            elm->m_dirc[1] = atan2f( spP[2] - cpP[2], ccGetDist( spP, cpP ) );
            elm->m_dirc[2] = ccGetDirc( spP, cpP );
            ccVu0ClearVector( offset );
            offset[0] = ( 1.0 - fabs( ccRandF( 0.5f ) ) ) * 1000.0;
            sceVu0UnitMatrix( mat );
            sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
            sceVu0ApplyMatrix( offset, mat, offset );
            sceVu0AddVector( cpP, spP, offset );
            ccTransPosP2W( needle[i].cp[1], cpP );
            needle[i].status = 0;
            needle[i].splineTime = 0.0f;
            needle[i].interval = ccRand() % 15 + 15;
            sceVu0CopyVector( elm->m_pos, sp );
            sceVu0CopyVector( elm->m_sp, sp );
            sceVu0CopyVector( elm->m_ep, ep );
            elm->SetFade( 0.0f, 1.0f, 15.0f );
            elm->SetScaleAnm( 0.0f, 1.0f, 15.0f );
        }
    }

    ROOTS_T *roots;
    float rot;

    roots = m_rootsTbl;
    rot = 0.0f;
    for ( int i = 0; i < 8; i++ )
    {
        sceVu0CopyVector( roots->pos, m_pos );
        roots->pos[0] += 100.0f * cosf( rot );
        roots->pos[1] += 100.0f * sinf( rot );
        rot += PI / 4.0f;
        if ( rot > PI )
        {
            rot -= PI * 2.0f;
        }
    }
}

/*
================
ccTreeSummonsElement::~ccTreeSummonsElement
================
*/
ccTreeSummonsElement::~ccTreeSummonsElement()
{
    if ( m_needleTbl )
    {
        delete[] m_needleTbl;
    }
    delete m_cmpTree;
    delete m_anmRoots;
    m_gpLeaf->SetPause( 0 );
    m_gpLeaf->ParticleKill();
}

/*
================
ccTreeSummonsElement::Main
================
*/
#ifdef NON_MATCHING // 004f6420 Main__20ccTreeSummonsElementFv OPEN: 583 of 772 words, register: this and the roots table pointer take s0 and s1 the other way round, and level 3's last AnimateFade result is not preset to 1
void ccTreeSummonsElement::Main()
{
    ROOTS_T *rootsTbl;
    ccClump *tree;
    ccAnm *roots;
    float transparency;
    float scale[4];
    int i;

    tree = m_cmpTree;
    roots = m_anmRoots;
    transparency = m_transparency;
    rootsTbl = m_rootsTbl;
    if ( ccSkillEntryCheck( m_skillPtr ) )
    {
        sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    }
    sceVu0ScaleVector( scale, m_scale, 0.5f );
    for ( i = 0; i < 8; i++ )
    {
        roots->SetMatrix_PosRotZYXScale( rootsTbl->pos, m_dirc, scale );
        roots->SetLocalTp( m_transparency );
        roots->Draw();
        rootsTbl++;
    }
    switch ( m_level )
    {
    case 3:
        switch ( m_proccess )
        {
        case 0:
        {
            int fadeEnd;
            int scaleEnd;

            fadeEnd = AnimateFade();
            scaleEnd = AnimateScale();
            tree->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
            tree->SetTransparency( transparency );
            tree->Draw();
            roots->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
            roots->SetLocalTp( transparency );
            roots->Draw();
            if ( fadeEnd && scaleEnd )
            {
                SetFade( 1.0f, 0.0f, 15.0f );
                m_gpLeaf->SetPause( 0 );
                m_proccess++;
            }
            break;
        }
        case 1:
        {
            int fadeEnd;

            tree->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
            tree->SetTransparency( transparency );
            tree->Draw();
            roots->Animate();
            roots->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
            roots->SetLocalTp( transparency );
            roots->Draw();
            if ( m_count >= 120 )
            {
                if ( m_count == 120 )
                {
                    m_gpLeaf->SetPause( 1 );
                    if ( ccSkillEntryCheck( m_skillPtr ) )
                    {
                        ccSkillElementDamage( m_skillPtr );
                    }
                }

                fadeEnd = AnimateFade();
                if ( fadeEnd )
                {
                    m_delFlag = 1;
                }
            }
            if ( !( m_count & 15 ) )
            {
                ccSeOn3D( 56, m_tPos );
                if ( checkCameraShakeRange( m_tPos ) )
                {
                    ccMenu->menuNoiz->SetNoizBs( 20 );
                    cameraShake( 2, 2, 20, 2 );
                }
            }
            m_count++;
            break;
        }
        }
        break;
    case 4:
        if ( !( ++m_count & 15 ) )
        {
            ccSeOn3D( 56, m_tPos );
            if ( checkCameraShakeRange( m_tPos ) )
            {
                ccMenu->menuNoiz->SetNoizBs( 20 );
                cameraShake( 2, 2, 20, 2 );
            }
        }
        switch ( m_proccess )
        {
        case 0:
        {
            int fadeEnd;
            int scaleEnd;

            fadeEnd = AnimateFade();
            scaleEnd = AnimateScale();
            tree->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
            tree->SetTransparency( transparency );
            tree->Draw();
            roots->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
            roots->SetLocalTp( transparency );
            roots->Draw();
            if ( fadeEnd && scaleEnd )
            {
                m_gpLeaf->SetPause( 0 );
                m_proccess++;
            }
            break;
        }
        case 1:
        {
            int allEnd;
            NEEDLE_T *needle;
            ccEffectElement *elm;
            int i;

            needle = m_needleTbl;
            tree->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
            tree->SetTransparency( transparency );
            tree->Draw();
            roots->Animate();
            roots->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
            roots->SetLocalTp( transparency );
            roots->Draw();
            allEnd = 1;
            for ( i = 0; i < 32; i++ )
            {
                elm = &needle[i].elm;
                elm->Main();
                switch ( needle[i].status )
                {
                case 0:
                    if ( needle[i].interval-- < 0 )
                    {
                        needle[i].status++;
                    }
                    allEnd = 0;
                    break;
                case 1:
                {
                    int fadeEnd;
                    int scaleEnd;

                    fadeEnd = elm->AnimateFade();
                    scaleEnd = elm->AnimateScale();
                    if ( fadeEnd && scaleEnd )
                    {
                        needle[i].status++;
                    }
                    allEnd = 0;
                    break;
                }
                case 2:
                {
                    float posP[4];
                    float np[4];
                    float npP[4];
                    float radY;
                    float radZ;

                    ccBezierPoint( np, elm->m_sp, needle[i].cp[0], needle[i].cp[1], elm->m_ep,
                                   needle[i].splineTime );
                    ccTransPosP2W( np, np );
                    np[3] = 1.0f;
                    ccTransPosW2P( posP, elm->m_pos );
                    ccTransPosW2P( npP, np );
                    radY = atan2f( posP[2] - npP[2], ccGetDist( posP, npP ) );
                    radZ = ccGetDirc( posP, npP );
                    elm->m_dirc[1] = radY;
                    elm->m_dirc[2] = radZ;
                    sceVu0CopyVector( elm->m_pos, np );
                    needle[i].splineTime += 0.03f;
                    if ( needle[i].splineTime > 1.0f )
                    {
                        float dirc[4];

                        needle[i].status++;
                        needle[i].interval = 0;
                        elm->SetFade( 1.0f, 0.0f, 15.0f );
                        ccVu0ClearVector( dirc );
                        dirc[1] = ccRandF( PI );
                        dirc[2] = ccRandF( PI );
                        effSummonRingElement( elm->m_pos, dirc, 196 );
                        effSkillBreakSE( elm->m_pos, 32 );
                        if ( i == 0 && ccSkillEntryCheck( m_skillPtr ) )
                        {
                            ccSkillElementDamage( m_skillPtr );
                        }
                    }
                    allEnd = 0;
                    break;
                }
                case 3:
                    if ( 15 < needle[i].interval++ )
                    {
                        if ( elm->AnimateFade() )
                        {
                            needle[i].status++;
                        }
                    }
                    allEnd = 0;
                    break;
                }
            }
            if ( allEnd )
            {
                m_delFlag = 1;
            }
            break;
        }
        }
        break;
    }
}
#endif

/*
================
ccGoblinSummonsElement::ccGoblinSummonsElement
================
*/
ccGoblinSummonsElement::ccGoblinSummonsElement( ccSkill *skillPtr, int level )
{
    float tpos[4];
    float tposP[4];
    float basePos[4];
    float basePosP[4];
    int levelCount[4] = { 0, 0, 8, 16 };

    sceVu0CopyVector( tpos, skillPtr->tPos );
    ccTransPosW2P( tposP, tpos );
    sceVu0CopyVector( basePosP, tposP );
    basePosP[2] += 180.0f;
    ccTransPosP2W( basePos, basePosP );
    sceVu0CopyVector( m_genPosP, tposP );
    m_genPosP[2] += 680.0f;
    ccTransPosP2W( m_genPos, m_genPosP );
    sceVu0CopyVector( m_pos, basePos );
    sceVu0CopyVector( m_sp, basePos );
    sceVu0CopyVector( m_ep, tpos );
    m_skillPtr = skillPtr;
    m_target = skillPtr->target;
    m_level = level;
    sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    for ( int i = 0; i < levelCount[m_level - 1]; i++ )
    {
        float dirc[4];

        dirc[1] = ccRandF( PI );
        dirc[2] = ccRandF( PI );
        effSummonRingElement( m_pos, dirc, 166 );
    }
    m_starTbl = 0;
    m_elements = 0;
    switch ( level )
    {
    case 3:
    {
        float offset[4];
        float sp[4];
        float spP[4];
        float ep[4];
        float epP[4];
        float mat[4][4];
        ccStarElement *elm;
        STAR_T *star;
        float d;

        m_starTbl = new STAR_T[8];
        star = m_starTbl;
        for ( int i = 0; i < 8; i++ )
        {
            elm = &star->elm;
            sceVu0CopyVector( sp, m_tPos );
            ccTransPosW2P( spP, sp );
            ccVu0ClearVector( offset );
            offset[0] = 100.0 + fabs( ccRandF( 400.0f ) );
            offset[2] = 680.0f;
            sceVu0UnitMatrix( mat );
            sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
            sceVu0ApplyMatrix( offset, mat, offset );
            sceVu0AddVector( spP, offset, spP );
            ccTransPosP2W( sp, spP );
            sceVu0CopyVector( epP, spP );
            epP[2] += 1000.0f;
            d = ccHitCheckLM2( spP, epP, 0x20000000 );
            if ( d == -1.0f )
            {
                ccRandF( PI );
                sceVu0CopyVector( epP, spP );
                epP[2] = tposP[2] + ccRandF( 200.0f );
            }
            ccTransPosP2W( ep, epP );
            sceVu0CopyVector( elm->m_sp, sp );
            sceVu0CopyVector( elm->m_ep, ep );
            sceVu0CopyVector( elm->m_pos, sp );
            elm->m_gpTail->SetPause( 1 );
            elm->SetScale( 3.0f );
            elm->SetFade( 0.0f, 1.0f, 5.0f );
            elm->m_accel[2] = elm->m_speed[2] = -10.0f;
            star->interval = i * 5;
            star->status = 0;
            star++;
        }
        break;
    }
    case 4:
    {
        ELEMENT_T *elements;
        ccParticleGeneratorParam *gen;
        ccParticleForceFieldParam *ff;
        ccParticleGenerator *gp;

        m_elements = new ELEMENT_T[8];
        elements = m_elements;
        gen = &effElementGeneratorTbl[9];
        ff = &effElementFFTbl[17];
        for ( int i = 0; i < 8; i++ )
        {
            gp = new ccParticleGenerator( gen, ff, 0, 0, 0 );
            gp->SyncPos( elements[i].pos );
            gp->pTexMod = 109;
            startParticleGenerator( gp );
            gp->SetPause( 1 );
            sceVu0CopyVector( elements[i].pos, m_genPos );
            elements[i].status = 0;
            elements[i].gp = gp;
        }
        break;
    }
    }
}

/*
================
ccGoblinSummonsElement::~ccGoblinSummonsElement
================
*/
ccGoblinSummonsElement::~ccGoblinSummonsElement()
{
    int i;

    if ( m_starTbl )
    {
        delete[] m_starTbl;
    }
    if ( m_elements )
    {
        for ( i = 0; i < 8; i++ )
        {
            m_elements[i].gp->SetPause( 0 );
            m_elements[i].gp->ParticleKill();
        }
        delete[] m_elements;
    }
}

/*
================
ccGoblinSummonsElement::Main
================
*/
void ccGoblinSummonsElement::Main()
{
    int allEnd;

    allEnd = 1;
    switch ( m_level )
    {
    case 3:
    {
        ccStarElement *elm = 0;    // the debug info records it and nothing reads it
        STAR_T *star;
        int i;
        float v[4];

        star = m_starTbl;
        for ( i = 0; i < 8; i++ )
        {
            if ( !star->elm.m_delFlag )
            {
                switch ( star->status )
                {
                case 0:
                    if ( star->interval-- < 0 )
                    {
                        star->status++;
                        ccSeOn3D( 75, star->elm.m_pos );
                    }
                    break;
                case 1:
                    star->elm.Main();
                    star->elm.AnimateFade();
                    sceVu0AddVector( star->elm.m_pos, star->elm.m_pos, star->elm.m_speed );
                    sceVu0AddVector( star->elm.m_speed, star->elm.m_speed, star->elm.m_accel );
                    if ( star->elm.m_speed[2] < -200.0f )
                    {
                        star->elm.m_speed[2] = -200.0f;
                    }
                    if ( star->elm.m_pos[2] <= star->elm.m_ep[2] )
                    {
                        star->elm.m_delFlag = 1;
                        star->elm.m_gpTail->SetPause( 1 );
                        ccVu0ClearVector( v );
                        effExplode3( star->elm.m_ep, v, 1.5f, -1 );
                        effSkillBreakSE( m_pos, 16 );
                        v[0] = DEG2RAD( -16384 );
                        v[2] = ccRandF( PI );
                        effRadiateSomething2( star->elm.m_ep, v, 45.0f, -1, 16 );
                        star->status++;
                    }
                    break;
                }
                allEnd = 0;
            }
            star++;
        }
        if ( allEnd )
        {
            if ( ccSkillEntryCheck( m_skillPtr ) )
            {
                ccSkillElementDamage( m_skillPtr );
            }
            m_delFlag = 1;
        }
        break;
    }
    case 4:
    {
        ELEMENT_T *elements;
        float np[4];
        float npP[4];
        float posP[4];
        float splineTime;
        ccSkill *skillPtr;
        float genPosP[4];
        int i;
        float spd[4];
        float dirc[4];
        short tex;
        ccEffectElement *eff;

        elements = m_elements;
        skillPtr = m_skillPtr;
        sceVu0CopyVector( genPosP, m_genPosP );
        for ( i = 0; i < 8; i++ )
        {
            if ( elements->status )
            {
                ccBezierPoint( npP, genPosP, elements->cpP[0], elements->cpP[1], elements->epP,
                               elements->splineTime );
                ccTransPosP2W( npP, npP );
                npP[3] = 1.0f;
                ccTransPosW2P( posP, elements->pos );
                ccTransPosP2W( np, npP );
                splineTime = elements->splineTime;
                splineTime += elements->splineSpd;
                if ( splineTime >= 1.0f )
                {
                    tex = abs( (int)( ccSys->count & 7 ) );
                    ccVu0ClearVector( spd );
                    ccVu0ClearVector( dirc );
                    elements->status = 0;
                    if ( i & 1 )
                    {
                        eff = effExplode3( elements->ep, spd, 2.0f, -1 );
                        if ( eff )
                        {
                            eff->SetScaleAnm( 1.0f, 3.0f, 15.0f );
                        }
                    }
                    if ( checkCameraShakeRange( m_tPos ) )
                    {
                        ccMenu->menuNoiz->SetNoizBs( 20 );
                        cameraShake( 2, 2, 20, 2 );
                    }
                    dirc[0] = DEG2RAD( -16384 );
                    effSkillBreakSE( skillPtr->tPos, 16 );
                }
                elements->splineTime = splineTime;
                sceVu0CopyVector( elements->pos, np );
                sceVu0CopyVector( elements->star.m_pos, np );
                elements->star.Main();
                allEnd = 0;
            }
            elements++;
        }
        if ( m_count++ < 60 )
        {
            if ( m_count & 31 )
            {
                _EntryElement( 3 );
            }
        }
        else if ( allEnd )
        {
            if ( ccSkillEntryCheck( m_skillPtr ) )
            {
                ccSkillElementDamage( m_skillPtr );
            }
            m_delFlag = 1;
        }
        break;
    }
    }
}

/*
================
ccGoblinSummonsElement::_EntryElement
================
*/
void ccGoblinSummonsElement::_EntryElement( int n )
{
    int index;
    ELEMENT_T *elm;
    float offset[4];
    float mat[4][4];
    float gposP[4];
    float cpP[4];
    float tposP[4];
    float epP[4];
    int i;
    ccStarElement *star;

    elm = m_elements;
    ccTransPosW2P( tposP, m_ep );
    sceVu0CopyVector( gposP, m_genPosP );
    while ( n-- )
    {
        index = -1;
        for ( i = 0; i < 8; i++ )
        {
            if ( !elm[i].status )
            {
                index = i;
                break;
            }
        }
        if ( index == -1 )
        {
            break;
        }
        ccVu0ClearVector( offset );
        sceVu0UnitMatrix( mat );
        offset[0] = 100.0 + fabs( ccRandF( 1000.0f ) );
        sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( cpP, gposP, offset );
        sceVu0CopyVector( elm->cpP[0], cpP );
        sceVu0CopyVector( elm->cpP[1], cpP );
        ccTransPosP2W( elm->cp[0], cpP );
        ccTransPosP2W( elm->cp[1], cpP );
        ccVu0ClearVector( offset );
        offset[0] = fabs( ccRandF( 500.0f ) );
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( epP, tposP, offset );
        elm = &m_elements[index];
        ccTransPosP2W( elm->ep, epP );
        sceVu0CopyVector( elm->epP, epP );
        elm->status = 1;
        elm->gp->SetPause( 0 );
        elm->splineTime = 0.0f;
        elm->splineSpd = fabs( ccRandF( 0.02f ) ) + 0.02f;
        sceVu0CopyVector( elm->pos, m_genPos );
        star = &elm->star;
        sceVu0CopyVector( star->m_sp, elm->pos );
        sceVu0CopyVector( star->m_ep, elm->ep );
        sceVu0CopyVector( star->m_pos, elm->pos );
        star->SetScale( 3.0f );
        star->m_gpTail->SetPause( 1 );
    }
}

/*
================
ccMagicCircleElement::ccMagicCircleElement
================
*/
ccMagicCircleElement::ccMagicCircleElement( int attr )
{
    ccClutChunk *cltOld;
    char *name;
    ccClutChunk *clt;

    ccStream *ccsc = ccStream::GetCCSAdrs( "particle" );
    char *cltTbl[7] = { "CLT_x031c1", "CLT_x031c2", "CLT_x031c3", "CLT_x031c4", "CLT_x031c5", "CLT_x031c6", "CLT_x031" };

    m_attr = attr & 0xfc;
    m_cmpCircle = new ccClump( ccsc, "CMP_x031" );
    // the switch reads m_attr, which is still the 0 the base constructor set: attr is never used
    switch ( m_attr )
    {
    case 0x10:
        name = cltTbl[0];
        break;
    case 0x40:
        name = cltTbl[1];
        break;
    case 0x20:
        name = cltTbl[2];
        break;
    case 0x80:
        name = cltTbl[3];
        break;
    case 4:
        name = cltTbl[5];
        break;
    default:
        if ( m_attr == 8 )
        {
            name = 0;
        }
        else
        {
            name = cltTbl[4];
        }
        break;
    }
    if ( name )
    {
        clt = (ccClutChunk *)ccsc->GetChunk( name );
        cltOld = (ccClutChunk *)ccsc->GetChunk( cltTbl[6] );
        m_cmpCircle->Duplicate( 0x2000 );
        m_cmpCircle->ChangeClut( clt, cltOld );
    }
    m_cmpCircle->SetFogSw( 0 );
    m_fadeSpd = 0.0f;
    m_fadeLimit = 1.0f;
    m_scaleSpd = 0.0f;
    m_scaleLimit = 1.0f;
}

/*
================
ccMagicCircleElement::~ccMagicCircleElement
================
*/
ccMagicCircleElement::~ccMagicCircleElement()
{
    delete m_cmpCircle;
}

/*
================
ccMagicCircleElement::Draw
================
*/
void ccMagicCircleElement::Draw()
{
    float s;
    float t;
    ccClump *cmp;

    cmp = m_cmpCircle;
    cmp->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
    cmp->SetTransparency( m_transparency );
    cmp->Draw();
    if ( m_scaleSpd != 0.0f )
    {
        s = m_scale[0] + m_scaleSpd;
        if ( m_scaleSpd > 0.0f )
        {
            if ( s >= m_scaleLimit )
            {
                s = m_scaleLimit;
                m_scaleSpd = 0.0f;
                m_status[1]++;
            }
        }
        else if ( s <= m_scaleLimit )
        {
            s = m_scaleLimit;
            m_scaleSpd = 0.0f;
            m_status[1]++;
        }
        SetScale( s );
    }
    if ( m_fadeSpd != 0.0f )
    {
        t = m_transparency;
        t += m_fadeSpd;
        if ( m_fadeSpd > 0.0f )
        {
            if ( t >= m_fadeLimit )
            {
                t = m_fadeLimit;
                m_fadeSpd = 0.0f;
                m_status[0]++;
            }
        }
        else if ( t <= m_fadeLimit )
        {
            t = m_fadeLimit;
            m_fadeSpd = 0.0f;
            m_status[0]++;
        }
        m_transparency = t;
    }
}

/*
================
ccLightBallElement::~ccLightBallElement
================
*/
ccLightBallElement::~ccLightBallElement()
{
    if ( m_gpBall )
    {
        m_gpBall->SetPause( 0 );
        m_gpBall->ParticleKill();
    }
}

/*
================
ccLightBallElement::Init
================
*/
void ccLightBallElement::Init( float *pos, short attr )
{
    ccParticleGeneratorParam *gen;
    ccParticleForceFieldParam *ff;
    short tex;

    sceVu0CopyVector( m_pos, pos );
    sceVu0CopyVector( m_sp, pos );
    if ( attr >= 8 )
    {
        tex = 31;
    }
    else
    {
        if ( attr < 0 )
        {
            attr = 0;
        }
        tex = attr + 109;
    }
    gen = &effElementGeneratorTbl[12];
    ff = &effElementFFTbl[14];
    m_gpBall = new ccParticleGenerator( gen, ff, 0, 0, 0 );
    m_gpBall->SyncPos( m_pos );
    m_gpBall->SetDistSW( 0 );
    m_gpBall->pTexMod = tex;
    startParticleGenerator( m_gpBall );
}

/*
================
ccDarkHandElement::ccDarkHandElement
================
*/
ccDarkHandElement::ccDarkHandElement()
{
    ccStream *ccsc;

    ccsc = ccStream::GetCCSAdrs( "particle" );
    SetFade( 0.0f, 1.0f, 6.0f );
    m_hand = new ccAnm;
    m_hand->SetAnm( ccsc, "ANM_x605", 0 );
    ccVu0ClearVector( m_offset );
}

/*
================
ccDarkHandElement::~ccDarkHandElement
================
*/
ccDarkHandElement::~ccDarkHandElement()
{
    delete m_hand;
}

/*
================
ccDarkHandElement::Draw
================
*/
#ifdef NON_MATCHING // 004f8de0 Draw__17ccDarkHandElementFv OPEN: 179 of 223 words, schedule: in the bounce branch retail loads m_speed[0] before the -0.5 constant (one more nop, so every later word shifts)
void ccDarkHandElement::Draw()
{
    int cnt;
    float offset[4];
    int LIFTUP;
    int STOP;
    int WAIT;
    float spP[4];
    ccAnm *hand;

    LIFTUP = 14;
    STOP = 17;
    WAIT = 60;
    cnt = m_count++;
    hand = m_hand;
    ccTransPosW2P( spP, m_sp );
    sceVu0CopyVector( offset, m_offset );
    if ( cnt == 0 )
    {
        offset[2] = -500.0f;
        m_speed[0] = m_speed[1] = m_speed[2] = 45.0f;
    }
    else if ( cnt < LIFTUP )
    {
        m_speed[0] = m_speed[1] = m_speed[2] = m_speed[0] - 1.1f;
        offset[2] += m_speed[0];
    }
    else if ( cnt < STOP )
    {
        m_speed[0] = m_speed[1] = m_speed[2] = -0.5f * m_speed[0];
        offset[2] += m_speed[0];
    }
    else if ( cnt < WAIT )
    {
        if ( cnt == STOP )
        {
            ccSeOn3D( 56, m_pos );
        }
        m_speed[0] = m_speed[1] = m_speed[2] = -10.0f;
    }
    else
    {
        offset[2] += m_speed[0];
    }
    hand->Animate();
    hand->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
    hand->SetLocalTp( m_transparency );
    hand->Draw();
    sceVu0CopyVector( m_offset, offset );
    sceVu0AddVector( spP, spP, offset );
    ccTransPosP2W( m_pos, spP );
    switch ( m_proccess )
    {
    case 0:
        if ( cnt < LIFTUP )
        {
            AnimateFade();
        }
        else
        {
            SetFade( 1.0f, 0.0f, 10.0f );
            m_proccess++;
        }
        break;
    case 1:
        if ( cnt > WAIT )
        {
            if ( AnimateFade() )
            {
                m_delFlag = 1;
            }
        }
        break;
    }
}
#endif

/*
================
ccDarkBallElement::ccDarkBallElement
================
*/
#ifdef NON_MATCHING // 004f9160 __ct__17ccDarkBallElementFv OPEN: 20 of 264 words, register: the shared zero of the two bitfield stores and the generator pointer take a1 and a2 the other way round
ccDarkBallElement::ccDarkBallElement()
{
    ccStream *ccsc = ccStream::GetCCSAdrs( "particle" );
    ccParticleGeneratorParam *gen;
    ccParticleForceFieldParam *ff;

    m_effDark = new ccEff( (ccEffChunk *)ccsc->GetChunk( "EFF_x000" ), 1 );
    m_effDark->SetFogSw( 0 );
    m_effDark->SetBlendType( 2 );
    m_effDark->tex.clutChunk = (ccClutChunk *)ccsc->GetChunk( "CLT_x000c7" );
    gen = &effElementGeneratorTbl[4];
    ff = &effElementFFTbl[11];
    m_gpConv = new ccParticleGenerator( gen, ++ff, ff, 0, 0 );
    ccSetGeneratorPos( m_gpConv, m_pos );
    m_gpConv->SetDistSW( 0 );
    m_gpConv->gSyncFlag = 1;
    m_gpConv->SyncPos( m_pos );
    startParticleGenerator( m_gpConv );
    m_gpConv->SetPause( 1 );
    int texTbl[3] = { 123, 120, 119 };

    gen = &effElementGeneratorTbl[5];
    m_gpStar = new ccParticleGenerator( gen, 0, 0, 0, 0 );
    ccSetGeneratorPos( m_gpStar, m_pos );
    m_gpStar->SetDistSW( 0 );
    m_gpStar->pTexMod = texTbl[0];
    m_gpStar->gSyncFlag = 1;
    m_gpStar->SyncPos( m_pos );
    startParticleGenerator( m_gpStar );
    m_gpStar->SetPause( 1 );
}
#endif

/*
================
ccDarkBallElement::~ccDarkBallElement
================
*/
ccDarkBallElement::~ccDarkBallElement()
{
    delete m_effDark;
    m_gpConv->SetPause( 0 );
    m_gpConv->ParticleKill();
    m_gpStar->SetPause( 0 );
    m_gpStar->ParticleKill();
}

/*
================
ccDarkBallElement::Draw
================
*/
void ccDarkBallElement::Draw()
{
    ccEff *eff;

    eff = m_effDark;
    eff->scaleX = eff->scaleY = m_scale[0];
    eff->Draw( m_pos, 0 );
    if ( m_proccess++ == 0 )
    {
        m_gpStar->SetPause( 0 );
    }
}

/*
================
ccFireElement::ccFireElement
================
*/
ccFireElement::ccFireElement()
{
    ccStream *ccsc;

    ccsc = ccStream::GetCCSAdrs( "particle" );
    m_anmFire = new ccAnm;
    m_anmFire->SetAnm( ccsc, "ANM_x300", 0 );
    m_anmFire->SetFogSw( 0 );
    m_cmpKasa = new ccClump( ccsc, "CMP_x100" );
    m_cmpKasa->SetFogSw( 0 );
    m_kasaRot = 0.0f;
    m_syncSW = 1;
    m_count = 0;
}

/*
================
ccFireElement::~ccFireElement
================
*/
ccFireElement::~ccFireElement()
{
    delete m_anmFire;
    delete m_cmpKasa;
}

/*
================
ccFireElement::Draw
================
*/
void ccFireElement::Draw()
{
    float mat[4][4];
    int anmEnd;
    ccAnm *fire;
    ccClump *kasa;

    fire = m_anmFire;
    kasa = m_cmpKasa;
    sceVu0UnitMatrix( mat );
    mat[0][0] = m_scale[0];
    mat[1][1] = m_scale[1];
    mat[2][2] = m_scale[2];
    sceVu0RotMatrixY( mat, mat, m_kasaRot );
    sceVu0RotMatrixZ( mat, mat, PI / 2.0f );
    sceVu0RotMatrixX( mat, mat, m_dirc[0] );
    sceVu0RotMatrixY( mat, mat, m_dirc[1] );
    sceVu0RotMatrixZ( mat, mat, m_dirc[2] );
    sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
    sceVu0TransMatrix( mat, mat, m_pos );
    anmEnd = fire->AnimateForward();
    ccSetCoordMatrix( fire, mat );
    fire->SetLocalTp( m_transparency );
    fire->Draw();
    if ( anmEnd )
    {
        fire->SetAnm( fire->anmChunk, 0 );
    }
    ccSetCoordMatrix( kasa, mat );
    kasa->SetTransparency( m_transparency );
    kasa->Draw();
    m_kasaRot += 0.10471976f;
    if ( m_kasaRot > PI )
    {
        m_kasaRot -= 2.0f * PI;
    }
}

/*
================
ccNeedleElement::ccNeedleElement
================
*/
ccNeedleElement::ccNeedleElement()
{
    ccStream *ccsc = ccStream::GetCCSAdrs( "particle" );
    char *nameTbl[4] = { "CMP_x406a", "CMP_x406b", "CMP_x406c", "CMP_x406e" };

    m_needle = new ccClump;
    m_needle->Init( (ccClumpChunk *)ccsc->GetChunk( nameTbl[abs( ccRand() & 3 )] ) );
}

/*
================
ccNeedleElement::~ccNeedleElement
================
*/
ccNeedleElement::~ccNeedleElement()
{
    delete m_needle;
}

/*
================
ccNeedleElement::Draw
================
*/
void ccNeedleElement::Draw()
{
    ccClump *needle;

    needle = m_needle;
    needle->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
    needle->SetTransparency( m_transparency );
    needle->Draw();
}

/*
================
ccStarElement::ccStarElement
================
*/
ccStarElement::ccStarElement()
{
    ccParticleGeneratorParam *gen;
    ccParticleForceFieldParam *ff;
    ccStream *ccsc;

    ccsc = ccStream::GetCCSAdrs( "particle" );
    m_star.Init( (ccEffChunk *)ccsc->GetChunk( "EFF_x018" ), 1 );
    m_star.SetFogSw( 0 );
    gen = &effElementGeneratorTbl[8];
    ff = &effElementFFTbl[16];
    m_gpTail = new ccParticleGenerator( gen, ff, 0, 0, 0 );
    ccSetGeneratorPos( m_gpTail, m_pos );
    m_gpTail->SyncPos( m_pos );
    startParticleGenerator( m_gpTail );
    m_gpTail->SetPause( 1 );
}

/*
================
ccStarElement::~ccStarElement
================
*/
ccStarElement::~ccStarElement()
{
    if ( ccCheckParticleGenerator( m_gpTail ) )
    {
        m_gpTail->SetPause( 0 );
        m_gpTail->ParticleKill();
    }
}

/*
================
ccStarElement::Draw
================
*/
void ccStarElement::Draw()
{
    float rot;
    ccEff *eff;

    eff = &m_star;
    eff->scaleX = eff->scaleY = m_scale[0];
    eff->transparency = m_transparency;
    eff->rotate = m_dirc[1];
    eff->Draw( m_pos, 0 );
    rot = m_dirc[1];
    rot += 0.20943952f;
    if ( rot > PI )
    {
        rot -= 2.0f * PI;
    }
    m_dirc[1] = rot;
}

/*
================
ccRockElement::ccRockElement
================
*/
ccRockElement::ccRockElement()
{
    ccStream *ccsc = ccStream::GetCCSAdrs( "particle" );
    char *nameTbl[4] = { "CMP_x102a", "CMP_x102b", "CMP_x102c", "CMP_x102d" };
    m_cmpRock = new ccClump( ccsc, nameTbl[ccRand() & 3] );
}

/*
================
ccRockElement::~ccRockElement
================
*/
ccRockElement::~ccRockElement()
{
    delete m_cmpRock;
}

/*
================
ccRockElement::Draw
================
*/
void ccRockElement::Draw()
{
    ccClump *cmp;

    cmp = m_cmpRock;
    cmp->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
    cmp->SetTransparency( m_transparency );
    cmp->Draw();
}

/*
================
ccDarkElement::ccDarkElement
================
*/
ccDarkElement::ccDarkElement()
{
    int i;
    ccStream *ccsc;

    ccsc = ccStream::GetCCSAdrs( "particle" );
    m_cmpDark = new ccClump( ccsc, "CMP_x604" );
    for ( i = 0; i < 3; i++ )
    {
        m_dirc[i] = ccRandF( PI );
    }
}

/*
================
ccDarkElement::~ccDarkElement
================
*/
ccDarkElement::~ccDarkElement()
{
    delete m_cmpDark;
}

/*
================
ccDarkElement::Draw
================
*/
void ccDarkElement::Draw()
{
    int i;
    ccClump *cmp;

    cmp = m_cmpDark;
    cmp->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
    cmp->SetTransparency( m_transparency );
    cmp->Draw();
    for ( i = 1; i < 3; i++ )
    {
        m_dirc[i] += 0.20943952f;
        if ( m_dirc[i] > PI )
        {
            m_dirc[i] -= 2.0f * PI;
        }
    }
}

/*
================
ccThunderElement::ccThunderElement
================
*/
ccThunderElement::ccThunderElement()
{
    CONNECTION_T *co = m_connection; // the debug info records it; nothing reads it
    ccStream *ccscPtcl;

    ccscPtcl = ccStream::GetCCSAdrs( "particle" );
    m_bow = new ccClump( ccscPtcl, "CMP_x012" );
    m_bow->SetFogSw( 0 );
    m_anmIndex = 0;
    m_bShock = 0;
}

/*
================
ccThunderElement::~ccThunderElement
================
*/
ccThunderElement::~ccThunderElement()
{
    delete m_bow;
}

/*
================
ccThunderElement::Draw
================
*/
#ifdef NON_MATCHING // 004fabc0 Draw__16ccThunderElementFv OPEN: 12 of 242 words, register: the segment counter i and anmIndex have s4 and s5 the other way round
void ccThunderElement::Draw()
{
    CONNECTION_T *co;
    CONNECTION_T *nco;
    ccClump *bow;
    float pv[4];
    float rotz;
    float mat[4][4];
    float dist;
    float dist3D;
    float dircZ;
    float spP[4];
    float epP[4];
    float tposP[4];
    float posP[4];
    float tan;
    float transparency;
    int anmIndex;

    co = m_connection;
    nco = &co[1];
    bow = m_bow;
    anmIndex = m_anmIndex;
    transparency = m_transparency;
    sceVu0CopyVector( co->pos, m_sp );
    ccTransPosW2P( co->posP, co->pos );
    sceVu0CopyVector( co[19].pos, m_ep );
    ccTransPosW2P( co[19].posP, co[19].pos );
    ccTransPosW2P( spP, m_sp );
    ccTransPosW2P( epP, m_ep );
    co = nco;
    for ( int i = 0; i < 18; i++ )
    {
        pv[0] = ccRandF( 100.0f );
        pv[1] = 0.0f;
        pv[2] = 100.0f * -i - 100.0f;
        pv[3] = 1.0f;
        rotz = ccRandF( PI );
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixZ( mat, mat, rotz );
        sceVu0ApplyMatrix( pv, mat, pv );
        sceVu0AddVector( co->posP, pv, spP );
        ccTransPosP2W( co->pos, co->posP );
        co++;
    }
    co = nco - 1;
    for ( int i = 0; i < anmIndex; i++ )
    {
        sceVu0CopyVector( posP, co->posP );
        sceVu0CopyVector( tposP, nco->posP );
        dircZ = ccGetDirc( posP, tposP );
        dist = ccGetDist( posP, tposP );
        dist3D = ccGetDist3D( posP, tposP );
        tan = atan2f( co->pos[2] - nco->pos[2], dist );
        sceVu0UnitMatrix( mat );
        mat[0][0] = 3.0f;
        mat[1][1] = ( 1.0f / 900.0f ) * dist3D;
        mat[2][2] = 3.0f;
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
    if ( anmIndex != 19 )
    {
        anmIndex++;
        if ( anmIndex == 19 )
        {
            m_bShock = 1;
        }
    }
    if ( m_bShock == 1 )
    {
        m_endFlag = 1;
        m_status[0] = 1;
        m_bShock = 2;
    }
    if ( m_bShock == 2 )
    {
        float t;

        t = m_transparency;
        t -= 1.0f / 15.0f;
        if ( t < 0.0f )
        {
            t = 0.0f;
            m_delFlag = 1;
        }
        m_transparency = t;
    }
    m_anmIndex = anmIndex;
}
#endif

/*
================
ccIceElement::ccIceElement
================
*/
ccIceElement::ccIceElement( int type )
{
    ccStream *ccsc = ccStream::GetCCSAdrs( "particle" );
    char *nameTbl[9] = { "CMP_x201a", "CMP_x201b", "CMP_x201c", "CMP_x201d", "CMP_x202a", "CMP_x202b", "CMP_x202c", "CMP_x202d", "CMP_x203a" };

    if ( type < 0 || type > 8 )
    {
        type = abs( ccRand() ) % 8;
    }
    m_cmpIce = new ccClump( ccsc, nameTbl[type] );
}

/*
================
ccIceElement::~ccIceElement
================
*/
ccIceElement::~ccIceElement()
{
    delete m_cmpIce;
}

/*
================
ccIceElement::Draw
================
*/
void ccIceElement::Draw()
{
    float mat[4][4];

    sceVu0UnitMatrix( mat );
    mat[0][0] = m_scale[0];
    mat[1][1] = m_scale[1];
    mat[2][2] = m_scale[2];
    sceVu0RotMatrixX( mat, mat, m_dirc[0] );
    sceVu0RotMatrixY( mat, mat, m_dirc[1] );
    sceVu0RotMatrixZ( mat, mat, m_dirc[2] );
    sceVu0RotMatrixZ( mat, mat, -PI / 2.0f );
    sceVu0CopyVector( mat[3], m_pos );
    ccSetCoordMatrix( m_cmpIce, mat );
    m_cmpIce->SetTransparency( m_transparency );
    m_cmpIce->Draw();
}

/*
================
ccRingElement::~ccRingElement
================
*/
ccRingElement::~ccRingElement()
{
    delete EffCmp;
}

/*
================
ccRingElement::SetModel
================
*/
void ccRingElement::SetModel( int Mode )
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
}

/*
================
ccRingElement::ccRingElement
================
*/
ccRingElement::ccRingElement( float *VP, float *VR, float *VS, int Mode )
{
    ccClutChunk *old;
    ccClutChunk *tempChunk;
    int ClutFlg = 0; // the debug info records it; nothing reads it

    EnyFlg = 0;
    Flg = 0;
    Transparency = 1.0f;
    Tpoint = 0.05f;
    CLUTSTR = 0;
    SetModel( Mode );
    Effccsc = ccStream::GetCCSAdrs( "particle" );
    EffCmp = new ccClump( Effccsc, CMPSTR );
    EffCmp->SetFogSw( 0 );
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
}

/*
================
ccRingElement::Draw
================
*/
void ccRingElement::Draw()
{
    float t;

    if ( !EnyFlg )
    {
        EffCmp->SetMatrix_PosRotXYZScale( Pos, Rot, Scale );
    }
    else
    {
        t = Transparency;
        sceVu0AddVector( Scale, Scale, Spoint );
        EffCmp->SetMatrix_PosRotXYZScale( Pos, Rot, Scale );
        EffCmp->SetTransparency( t );
        t -= Tpoint;
        if ( t < 0.0f )
        {
            m_delFlag = 1;
        }
        Transparency = t;
    }
    EffCmp->Draw();
}

/*
================
ccFireBallElement::ccFireBallElement
================
*/
ccFireBallElement::ccFireBallElement()
{
    ccStream *ccsc;

    ccsc = ccStream::GetCCSAdrs( "particle" );
    m_anmBall = new ccAnm;
    m_anmBall->SetAnm( ccsc, "ANM_x300", 0 );
    m_anmBall->SetFogSw( 0 );
}

/*
================
ccFireBallElement::~ccFireBallElement
================
*/
ccFireBallElement::~ccFireBallElement()
{
    delete m_anmBall;
}

/*
================
ccFireBallElement::Draw
================
*/
void ccFireBallElement::Draw()
{
    int anmEnd;
    ccAnm *anm;

    anm = m_anmBall;
    anmEnd = anm->AnimateForward();
    anm->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
    anm->SetLocalTp( m_transparency );
    anm->Draw();
    if ( anmEnd )
    {
        anm->SetAnm( anm->anmChunk, 0 );
    }
}

/*
================
ccPlasmaBallElement::ccPlasmaBallElement
================
*/
ccPlasmaBallElement::ccPlasmaBallElement()
{
    ccStream *ccsc;

    ccsc = ccStream::GetCCSAdrs( "particle" );
    m_anmBall = new ccAnm;
    m_anmBall->SetAnm( ccsc, "ANM_x502", 0 );
    m_anmBall->SetFogSw( 0 );
}

/*
================
ccPlasmaBallElement::~ccPlasmaBallElement
================
*/
ccPlasmaBallElement::~ccPlasmaBallElement()
{
    delete m_anmBall;
}

/*
================
ccPlasmaBallElement::Draw
================
*/
void ccPlasmaBallElement::Draw()
{
    ccAnm *anm;

    anm = m_anmBall;
    anm->Animate();
    anm->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
    anm->SetLocalTp( m_transparency );
    anm->Draw();
}

/*
================
ccSoilUpheavalElement::ccSoilUpheavalElement
================
*/
ccSoilUpheavalElement::ccSoilUpheavalElement( int type )
{
    ccStream *ccsc = ccStream::GetCCSAdrs( "particle" );
    char *nameTbl[4] = { "CMP_x101a", "CMP_x101b", "CMP_x101c", "CMP_x101d" };

    m_attr = 4;
    if ( type < 0 || type > 3 )
    {
        type = abs( ccRand() & 3 );
    }
    m_rock.Init( (ccClumpChunk *)ccsc->GetChunk( nameTbl[type] ) );
    SetFade( 0.0f, 1.0f, 8.0f );
}

// invented name: the rock's fragments, light and flash as it bursts from the ground (retail inlines it: its
// rotation is no local of ccSoilUpheavalElement::Draw)
inline void ccSoilUpheavalElement::_Burst()
{
    float r[4];

    ccVu0ClearVector( r );
    r[0] = DEG2RAD( -16384 );
    r[2] = ccRandF( PI );
    effUpheavalFragment( m_pos, r, 40.0f, 2, 0 );
    effRadiateSomething2( m_pos, r, 45.0f, m_attr, 4 );
    ccVu0ClearVector( r );
    r[0] = DEG2RAD( -16384 );
    effUpheavalFlash( m_pos, r, 40.0f, 6, 0 );
}

/*
================
ccSoilUpheavalElement::Draw
================
*/
void ccSoilUpheavalElement::Draw()
{
    ccClump *rock;
    int LIFTUP;
    int STOP;
    int WAIT;
    int cnt;
    float offset[4];
    float speed[4];
    float spP[4];

    rock = &m_rock;
    LIFTUP = 14;
    STOP = 17;
    WAIT = 27;
    cnt = m_count++;
    rock->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
    rock->SetTransparency( m_transparency );
    rock->Draw();
    sceVu0CopyVector( offset, m_offset );
    sceVu0CopyVector( speed, m_speed );
    if ( cnt == 0 )
    {
        offset[2] = -1170.0f;
        speed[0] = 100.0f;
    }
    else if ( cnt < LIFTUP )
    {
        speed[0] += -1.1f;
        offset[2] += speed[0];
    }
    else if ( cnt < STOP )
    {
        speed[0] = -0.5f * speed[0];
        offset[2] += speed[0];
    }
    else if ( cnt < WAIT )
    {
        speed[0] = -10.0f;
    }
    else
    {
        offset[2] += speed[0];
    }
    sceVu0CopyVector( m_offset, offset );
    sceVu0CopyVector( m_speed, speed );
    ccTransPosW2P( spP, m_sp );
    sceVu0AddVector( spP, spP, offset );
    ccTransPosP2W( m_pos, spP );
    switch ( m_proccess )
    {
    case 0:
        if ( cnt < LIFTUP )
        {
            AnimateFade();
        }
        else
        {
            _Burst();
            effSummonRingElement( m_sp, m_dirc, 202 );
            SetFade( 1.0f, 0.0f, 10.0f );
            m_proccess++;
        }
        break;
    case 1:
        if ( cnt > WAIT )
        {
            if ( AnimateFade() )
            {
                m_delFlag = 1;
            }
        }
        break;
    }
}

/*
================
ccTreeUpheavalElement::ccTreeUpheavalElement
================
*/
ccTreeUpheavalElement::ccTreeUpheavalElement( int type )
{
    ccStream *ccsc = ccStream::GetCCSAdrs( "particle" );
    char *nameTbl[4] = { "CMP_x401a_1", "CMP_x401b_1", "CMP_x401c_1", "CMP_x401d_1" };

    m_attr = 32;
    if ( type < 0 || type > 3 )
    {
        type = abs( ccRand() & 3 );
    }
    m_tree.Init( (ccClumpChunk *)ccsc->GetChunk( nameTbl[type] ) );
    SetFade( 0.0f, 1.0f, 8.0f );
    m_scale[0] = m_scale[1] = m_scale[2] = 2.0f;
}

/*
================
ccTreeUpheavalElement::~ccTreeUpheavalElement
================
*/
ccTreeUpheavalElement::~ccTreeUpheavalElement()
{
}

/*
================
ccTreeUpheavalElement::Draw
================
*/
void ccTreeUpheavalElement::Draw()
{
    int LIFTUP;
    int STOP;
    int WAIT;
    int cnt;
    float offset[4];
    float speed[4];
    float spP[4];
    ccClump *tree;
    float r[4];

    LIFTUP = 14;
    STOP = 17;
    WAIT = 27;
    cnt = m_count++;
    tree = &m_tree;
    tree->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
    tree->SetTransparency( m_transparency );
    tree->Draw();
    sceVu0CopyVector( offset, m_offset );
    sceVu0CopyVector( speed, m_speed );
    if ( cnt == 0 )
    {
        offset[2] = -1170.0f;
        speed[0] = 100.0f;
    }
    else if ( cnt < LIFTUP )
    {
        speed[0] += -1.1f;
        offset[2] += speed[0];
    }
    else if ( cnt < STOP )
    {
        speed[0] = -0.5f * speed[0];
        offset[2] += speed[0];
    }
    else if ( cnt < WAIT )
    {
        speed[0] = -10.0f;
    }
    else
    {
        offset[2] += speed[0];
    }
    sceVu0CopyVector( m_offset, offset );
    sceVu0CopyVector( m_speed, speed );
    ccTransPosW2P( spP, m_sp );
    sceVu0AddVector( spP, spP, offset );
    ccTransPosP2W( m_pos, spP );
    switch ( m_proccess )
    {
    case 0:
        if ( cnt < LIFTUP )
        {
            AnimateFade();
        }
        else
        {
            effUpheavalFragment( m_pos, r, 40.0f, 2, 2 );
            effRadiateSomething2( m_pos, r, 45.0f, m_attr, 4 );
            ccVu0ClearVector( r );
            r[0] = DEG2RAD( -16384 );
            effUpheavalFlash( m_pos, r, 40.0f, 6, 2 );
            SetFade( 1.0f, 0.0f, 10.0f );
            m_proccess++;
        }
        break;
    case 1:
        if ( cnt > WAIT )
        {
            if ( AnimateFade() )
            {
                m_delFlag = 1;
            }
        }
        break;
    }
}

/*
================
ccBlantchElement::ccBlantchElement
================
*/
ccBlantchElement::ccBlantchElement()
{
    ccStream *ccsc = ccStream::GetCCSAdrs( "particle" );
    char *name[4] = { "CMP_x406a", "CMP_x406b", "CMP_x406c", "CMP_x406e" };

    m_cmpTree = new ccClump( ccsc, name[abs( ccRand() & 3 )] );
}

/*
================
ccBlantchElement::~ccBlantchElement
================
*/
ccBlantchElement::~ccBlantchElement()
{
    delete m_cmpTree;
}

/*
================
ccBlantchElement::Draw
================
*/
void ccBlantchElement::Draw()
{
    ccClump *tree;

    tree = m_cmpTree;
    tree->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
    tree->SetTransparency( m_transparency );
    tree->Draw();
}

/*
================
ccDarkBatElement::ccDarkBatElement
================
*/
ccDarkBatElement::ccDarkBatElement()
{
    ccStream *ccsc;

    ccsc = ccStream::GetCCSAdrs( "particle" );
    m_anmBat = new ccAnm;
    m_anmBat->SetAnm( ccsc, "ANM_x603", 0 );
}

/*
================
ccDarkBatElement::~ccDarkBatElement
================
*/
ccDarkBatElement::~ccDarkBatElement()
{
    delete m_anmBat;
}

/*
================
ccDarkBatElement::Draw
================
*/
void ccDarkBatElement::Draw()
{
    int anmEnd;
    ccAnm *anm;

    anm = m_anmBat;
    anmEnd = anm->AnimateForward();
    anm->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
    anm->SetLocalTp( m_transparency );
    anm->Draw();
    if ( anmEnd )
    {
        anm->SetAnm( anm->anmChunk, 0 );
    }
}

/*
================
ccExplodeElement::ccExplodeElement
================
*/
ccExplodeElement::ccExplodeElement( int attr )
{
    ccStream *ccsc = ccStream::GetCCSAdrs( "particle" );
    ccClutChunk *clut;
    ccObj *obj;
    char *nameTbl[4] = { "OBJ_x048", "OBJ_x049", "OBJ_x050", "OBJ_x051" };
    char *cltTbl[4] = { "CLT_x048", "CLT_x049", "CLT_x050", "CLT_x051" };
    char *c;
    char buff[32];
    int i;

    m_attr = attr;
    m_anm = new ccAnm;
    m_anm->SetAnm( ccsc, "ANM_x305", 0 );
    m_scale[0] = m_scale[1] = m_scale[2] = 2.0f;
    switch ( attr )
    {
    case 0x10:
        c = "";
        break;
    case 8:
        c = "c1";
        break;
    case 0x40:
        c = "c2";
        break;
    case 0x20:
        c = "c3";
        break;
    case 0x80:
        c = "c4";
        break;
    case 4:
        c = "c5";
        break;
    }
    for ( i = 0; i < 4; i++ )
    {
        obj = ccGetAnmObj( m_anm, nameTbl[i] );
        strcpy( buff, cltTbl[i] );
        strcat( buff, c );
        clut = (ccClutChunk *)ccsc->GetChunk( buff );
        obj->Duplicate( 0x2000 );
        if ( obj->model )
        {
            obj->model->ChangeClut( clut, (ccClutChunk *)0 );
        }
        ccSetObjFogSw( obj, 0 );
    }
}

/*
================
ccExplodeElement::~ccExplodeElement
================
*/
ccExplodeElement::~ccExplodeElement()
{
    delete m_anm;
}

/*
================
ccExplodeElement::Draw
================
*/
void ccExplodeElement::Draw()
{
    int anmEnd;
    ccAnm *anm;

    anm = m_anm;
    anmEnd = anm->AnimateForward();
    anm->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
    anm->SetLocalTp( m_transparency );
    anm->Draw();
    AnimateFade();
    AnimateScale();
    ccTransPosW2P( m_pos, m_pos );
    sceVu0AddVector( m_pos, m_pos, m_speed );
    ccTransPosP2W( m_pos, m_pos );
    if ( anmEnd )
    {
        m_delFlag = 1;
    }
}

/*
================
ccEnergyGrowElement::ccEnergyGrowElement
================
*/
#ifdef NON_MATCHING // 004fde60 __ct__19ccEnergyGrowElementFPfPfPfPfi MATCH-PENDING: R17, exact only with the (unsigned int) cast on the table index; retail keeps type - 134 unfolded from the array offset, type -= 134 leaves 2 words (the result in s1, retail v0)
ccEnergyGrowElement::ccEnergyGrowElement( float *gp, float *vp, float *rp, float *fp, int type )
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
    ccscPtcl = ccStream::GetCCSAdrs( "particle" );
    eff = (ccEffChunk *)ccscPtcl->GetChunk( "EFF_x005" );
    cltStr = 0;
    if ( type >= 134 && type <= 140 )
    {
        char *c[7] = { "CLT_x005", "CLT_x005c1", "CLT_x005c2", "CLT_x005c3", "CLT_x005c4", "CLT_x005c5", "CLT_x005c6" };

        cltStr = c[(unsigned int)(type - 134)];
    }
    if ( cltStr )
    {
        clt = (ccClutChunk *)ccscPtcl->GetChunk( cltStr );
    }
    m_energy.Init( eff, 1 );
    m_energy.tex.clutChunk = clt;
    m_energy.SetFogSw( 0 );
    m_energy.scaleX = m_energy.scaleY = 5.0f;
}
#endif

/*
================
ccEnergyGrowElement::~ccEnergyGrowElement
================
*/
ccEnergyGrowElement::~ccEnergyGrowElement()
{
    delete[] m_energyTbl;
}

/*
================
ccEnergyGrowElement::Draw
================
*/
void ccEnergyGrowElement::Draw()
{
    ENERGY_T *tbl;
    ccEff *eff;
    int tblNum;
    float t;
    float v;
    int allend;
    float movA;
    float movMax;
    float movV;

    eff = &m_energy;
    tblNum = m_tblNum;
    allend = 1;
    movA = m_movA;
    movMax = m_movMax;
    movV = m_movV;
    tbl = m_energyTbl;
    while ( tblNum-- )
    {
        if ( tbl->status )
        {
            allend = 0;
            eff->transparency = tbl->transparency;
            eff->Draw( tbl->pos, tbl->anmIndex );
            v = tbl->velocity;
            tbl->pos[2] += v;
            v += movA;
            if ( movV < movMax && v > movMax )
            {
                v = movMax;
            }
            tbl->velocity = v;
            switch ( tbl->status )
            {
            case 1:
                t = tbl->transparency;
                t += 1.0f / tbl->fadeIn;
                if ( t > 1.0f )
                {
                    t = 1.0f;
                    tbl->status++;
                }
                tbl->transparency = t;
                break;
            case 2:
                t = tbl->noFade;
                t -= 1.0f;
                if ( t < 0.0f )
                {
                    t = 0.0f;
                    tbl->status++;
                }
                tbl->noFade = t;
                break;
            case 3:
                t = tbl->transparency;
                t -= 1.0f / tbl->fadeOut;
                if ( t < 0.0f )
                {
                    t = 0.0f;
                    tbl->status = 0;
                }
                tbl->transparency = t;
                break;
            }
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
    if ( m_genRnd )
    {
        m_genV = (int)( m_genV * ccRandF( 1.0f, m_genRnd ) );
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
    else if ( m_life == 0 && allend )
    {
        m_delFlag = 1;
    }
}

/*
================
ccEnergyGrowElement::_Entry
================
*/
void ccEnergyGrowElement::_Entry( int n )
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
ccBubbleElement::ccBubbleElement
================
*/
ccBubbleElement::ccBubbleElement()
{
    ccStream *ccsc;

    ccsc = ccStream::GetCCSAdrs( "particle" );
    m_bubble = new ccEff( ccsc, "EFF_x006", 1 );
    m_bubble->SetFogSw( 0 );
    m_pat = 0;
    SetFade( 0.0f, 1.0f, 8.0f );
    SetScaleAnm( 0.0f, 10.0f, 8.0f );
}

/*
================
ccBubbleElement::~ccBubbleElement
================
*/
ccBubbleElement::~ccBubbleElement()
{
    delete m_bubble;
}

/*
================
ccBubbleElement::Draw
================
*/
#ifdef NON_MATCHING // 004fecd0 Draw__15ccBubbleElementFv OPEN: 2 of 149 words, register: the pattern-count comparison's result is in at where retail has v0
void ccBubbleElement::Draw()
{
    ccEff *eff;
    int fadeEnd;
    int scaleEnd;

    eff = m_bubble;
    eff->transparency = m_transparency;
    eff->scaleX = m_scale[0];
    eff->scaleY = m_scale[1];
    eff->Draw( m_pos, m_pat );
    m_pat++;
    if ( eff->patNum <= m_pat )
    {
        m_pat = 0;
    }
    fadeEnd = AnimateFade();
    scaleEnd = AnimateScale();
    switch ( m_proccess )
    {
    case 0:
        if ( fadeEnd && scaleEnd )
        {
            SetFade( 1.0f, 0.0f, 8.0f );
            SetScaleAnm( m_scale[0], 0.0f, 8.0f );
            m_proccess++;
        }
        break;
    case 1:
        if ( fadeEnd && scaleEnd )
        {
            m_delFlag = 1;
        }
        break;
    }
}
#endif

/*
================
ccFallElementGenerate
================
*/
#ifdef NON_MATCHING // 004fef30 ccFallElementGenerate__FP7ccSkillii MATCH-PENDING: R17, exact only with the u suffix on the first mask, which keeps the compiler from sharing it with the constructor argument's
ccEffectElement *ccFallElementGenerate( ccSkill *skillPtr, int atr, int level )
{
    ccEffectElement *eff;

    if ( ( atr & 0xfcu ) == 0x40 )
    {
        eff = new ccThunderFallElement( skillPtr, level );
    }
    else
    {
        eff = new ccFallElement( skillPtr, atr & 0xfc, level );
    }
    if ( ccEffectElementManager::Instance()->Entry( eff ) == false )
    {
        delete eff;
        eff = 0;
    }
    return eff;
}
#endif

/*
================
ccTornadeElement::ccTornadeElement
================
*/
ccTornadeElement::ccTornadeElement( ccSkill *skillPtr, int level )
{
    float r;
    float radius;
    int i;

    m_level = level;
    m_skillPtr = skillPtr;
    m_target = skillPtr->target;
    sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    m_skillType = m_skillPtr->param->type;
    r = 0.0f;
    radius = 300.0f;
    m_index = 0;
    for ( i = 0; i < 3; i++ )
    {
        ccVu0ClearVector( m_offsets[i] );
        m_offsets[i][0] = radius * cosf( r );
        m_offsets[i][1] = radius * sinf( r );
        r += 2.0943952f;
        if ( r > PI )
        {
            r -= 6.2831855f;
        }
    }
    ccVu0ClearVector( m_offsets[3] );
}

/*
================
ccTornadeElement::Main
================
*/
void ccTornadeElement::Main()
{
    if ( ccSkillEntryCheck( m_skillPtr ) )
    {
        sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
        if ( !ccCheckTarget( m_skillPtr->creator ) )
        {
            m_delFlag = 1;
            return;
        }
    }
    if ( m_level == 3 )
    {
        _Level3();
    }
    else
    {
        _Level4();
    }
}

/*
================
ccTornadeElement::_Rings
================
*/
inline void ccTornadeElement::_Rings( ccSkillParam *param, int level )
{
    effSkillTornadeRingsPos( m_tPos, m_offsets[m_index++], param->type & 0xfc, level );
}

/*
================
ccTornadeElement::_Level3
================
*/
void ccTornadeElement::_Level3()
{
    int START_1[4] = { 20, 25, 30, 35 };
    int START_2[4] = { 30, 35, 40, 45 };
    int BLUR = START_2[0] + 10;
    int TC1 = START_2[1] + 5;
    int TC2 = TC1 + 5;
    int TC3 = TC2 + 5;
    int TC4 = TC3 + 5;
    int TC5 = TC4 + 5;
    int TC6 = TC5 + 5;
    int TC7 = TC6 + 5;
    int TC8 = TC7 + 5;
    int TC9 = TC8 + 5;
    int count;
    float tPos[4];
    float tPosP[4];
    int index;
    ccChar *creator;
    ccChar *target;

    count = m_count++;
    index = -1;
    creator = 0;
    target = 0;
    if ( ccSkillEntryCheck( m_skillPtr ) )
    {
        creator = m_skillPtr->creator;
        target = m_skillPtr->target;
    }
    sceVu0CopyVector( tPos, m_tPos );
    ccTransPosW2P( tPosP, tPos );
    if ( count == START_1[0] )
    {
        index = 0;
    }
    else if ( count == START_1[1] )
    {
        index = 1;
    }
    else if ( count == START_1[2] )
    {
        index = 2;
    }
    if ( index >= 0 )
    {
        float p[4];

        effSkillTornadeSmoke( m_tPos, m_offsets[index], m_skillType & 0xfc, m_level );
        sceVu0AddVector( p, tPos, m_offsets[m_index] );
        effSummonRingElement( p, m_dirc, 195 );
    }
    index = -1;
    if ( count == START_2[0] )
    {
        index = 0;
    }
    else if ( count == START_2[1] )
    {
        index = 1;
    }
    else if ( count == START_2[2] )
    {
        index = 2;
    }
    if ( index >= 0 )
    {
        int sndcode[4] = { 58, 59, 60, 61 };
        float p[4];

        ccTransPosW2P( p, m_tPos );
        sceVu0AddVector( p, p, m_offsets[m_index] );
        ccTransPosP2W( p, p );
        ccSeOn3D( sndcode[m_level - 1], p );
        _Rings( m_skillPtr->param, 2 );
    }
    if ( count == TC1 || count == TC2 || count == TC3 || count == TC4 || count == TC5 || count == TC6 || count == TC7 || count == TC8 || count == TC9 )
    {
        if ( ccSkillEntryCheck( m_skillPtr ) )
        {
            if ( target && ccCheckTarget( target ) )
            {
                ccSkillDamage( creator, target, m_skillPtr );
            }
            else
            {
                ccSkillPosDamage( creator, m_skillPtr );
            }
        }
    }
    else if ( count > TC9 )
    {
        m_delFlag = 1;
    }
    if ( count == BLUR && checkCameraShakeRange( m_tPos ) )
    {
        ccMenu->menuNoiz->SetNoizBs( 20 );
        cameraShake( 2, 2, 20, 2 );
    }
}

/*
================
ccTornadeElement::_Level4
================
*/
void ccTornadeElement::_Level4()
{
    int level;
    int START_1[4] = { 20, 25, 30, 35 };
    int START_2[4] = { 30, 35, 40, 45 };
    int BLUR = START_2[0] + 10;
    int TC1 = START_2[3] + 5;
    int TC2 = TC1 + 5;
    int TC3 = TC2 + 5;
    int TC4 = TC3 + 5;
    int TC5 = TC4 + 5;
    int TC6 = TC5 + 5;
    int TC7 = TC6 + 5;
    int TC8 = TC7 + 5;
    int TC9 = TC8 + 5;
    int count;
    float tPos[4];
    float tPosP[4];
    int index;
    ccChar *target;
    ccChar *creator;

    count = m_count++;
    index = -1;
    target = 0;
    creator = 0;
    if ( ccSkillEntryCheck( m_skillPtr ) )
    {
        target = m_skillPtr->target;
        creator = m_skillPtr->creator;
    }
    sceVu0CopyVector( tPos, m_tPos );
    ccTransPosW2P( tPosP, tPos );
    if ( count == START_1[0] )
    {
        index = 0;
    }
    else if ( count == START_1[1] )
    {
        index = 1;
    }
    else if ( count == START_1[2] )
    {
        index = 2;
    }
    else if ( count == START_1[3] )
    {
        index = 3;
    }
    if ( index == 3 )
    {
        float p[4];

        ccSkillTornadeSmoke( m_tPos, m_offsets[index], m_skillPtr->param, 3 );
        sceVu0AddVector( p, tPos, m_offsets[m_index] );
        effSummonRingElement( p, m_dirc, 195 );
    }
    index = -1;
    if ( count == START_2[0] )
    {
        index = 0;
    }
    else if ( count == START_2[1] )
    {
        index = 1;
    }
    else if ( count == START_2[2] )
    {
        index = 2;
    }
    else if ( count == START_2[3] )
    {
        index = 3;
    }
    if ( index >= 0 )
    {
        level = 2;
        int sndcode[4] = { 58, 59, 60, 61 };
        float p[4];

        if ( index == 3 )
        {
            level = 4;
        }
        ccTransPosW2P( p, m_tPos );
        sceVu0AddVector( p, p, m_offsets[m_index] );
        ccTransPosP2W( p, p );
        ccSeOn3D( sndcode[level - 1], p );
        _Rings( m_skillPtr->param, level );
    }
    if ( count == TC1 || count == TC2 || count == TC3 || count == TC4 || count == TC5 || count == TC6 || count == TC7 || count == TC8 || count == TC9 )
    {
        if ( ccSkillEntryCheck( m_skillPtr ) )
        {
            if ( target && ccCheckTarget( target ) )
            {
                ccSkillDamage( creator, target, m_skillPtr );
            }
            else
            {
                ccSkillPosDamage( creator, m_skillPtr );
            }
        }
    }
    else if ( count > TC9 )
    {
        m_delFlag = 1;
    }
    if ( count == BLUR && checkCameraShakeRange( m_tPos ) )
    {
        ccMenu->menuNoiz->SetNoizBs( 20 );
        cameraShake( 0, 2, 20, 2 );
    }
}

/*
================
ccConvergenceElementGenerate
================
*/
ccEffectElement *ccConvergenceElementGenerate( ccSkill *skillPtr, int attr, int level )
{
    ccEffectElement *eff;

    eff = new ccConvergenceElement( skillPtr, attr & 0xfc, level );
    ccEffectElementManager::Instance()->Entry( eff );
    return eff;
}

/*
================
effSummonRingElement
================
*/
void effSummonRingElement( float *pos, float *dirc, int type )
{
    ccRingElement *eff;
    float s[4];

    s[0] = s[1] = s[2] = 1.0f;
    s[3] = 1.0f;
    eff = new ccRingElement( pos, dirc, s, type );
    eff->EnyFlg = 1;
    ccEffectElementManager::Instance()->Entry( eff );
}

/*
================
effEnergyGrow
================
*/
#ifdef NON_MATCHING // 004fff50 effEnergyGrow__FPfPfPfPfPfii OPEN: 4 of 87 words, register: type and life are held in s6 and s1 the other way round
ccEffectElement *effEnergyGrow( float *pos, float *gp, float *vp, float *rp, float *fp, int life, int type )
{
    ccEnergyGrowElement *eff;

    eff = new ccEnergyGrowElement( gp, vp, rp, fp, type );
    sceVu0CopyVector( eff->m_pos, pos );
    eff->m_life = life;
    ccEffectElementManager::Instance()->Entry( eff );
    return eff;
}
#endif

/*
================
effExplode3
================
*/
ccEffectElement *effExplode3( float *pos, float *spd, float scale, int attr )
{
    int attrTbl[6] = { 0x10, 8, 0x40, 0x20, 0x80, 4 };
    ccEffectElement *eff;

    if ( attr < 0 || attr > 5 )
    {
        attr = abs( ccRand() % 6 );
    }
    eff = new ccExplodeElement( attrTbl[attr] & 0xfc );
    sceVu0CopyVector( eff->m_pos, pos );
    sceVu0CopyVector( eff->m_speed, spd );
    eff->m_scale[0] = eff->m_scale[1] = eff->m_scale[2] = scale;
    if ( ccEffectElementManager::Instance()->Entry( eff ) == false )
    {
        delete eff;
        eff = 0;
    }
    return eff;
}

/*
================
effThunderShock
================
*/
void effThunderShock( float *pos, int type )
{
    ccEffectElement *eff;
    ccParticleGenerator *gp;
    ccParticleGeneratorParam *gen;
    ccParticleForceFieldParam *ff;
    int ringTex = 0; // the debug info records it; nothing reads it
    float spd[4];
    float dirc[4];

    // retail compares type with 0 and 3 and nothing uses the result
    if ( type < 0 || type > 2 )
    {
        type = 0;
    }
    ccVu0ClearVector( dirc );
    ccVu0ClearVector( spd );
    effSummonRingElement( pos, dirc, 200 );
    gen = &effElementGeneratorTbl[2];
    ff = &effElementFFTbl[8];
    gp = new ccParticleGenerator( gen, ff, ff++, 0, 0 );
    ccSetGeneratorPos( gp, pos );
    gp->pTexMod = 11;
    startParticleGenerator( gp );
    eff = effExplode3( pos, spd, 1.0f, 2 );
    if ( eff )
    {
        eff->SetScaleAnm( 1.0f, 5.0f, 15.0f );
    }
}

/*
================
ccSummonsElementGenerate
================
*/
ccEffectElement *ccSummonsElementGenerate( ccSkill *skillPtr, int attr, int level )
{
    float pos[4];
    ccSummonsSystemElement *eff;

    eff = new ccSummonsSystemElement( skillPtr, attr, level );
    ccEffectElementManager::Instance()->Entry( eff );
    sceVu0CopyVector( pos, skillPtr->tPos );
    return eff;
}

/*
================
ccSoilUpheavalMngrElement::ccSoilUpheavalMngrElement
================
*/
inline ccSoilUpheavalMngrElement::ccSoilUpheavalMngrElement( ccSkill *skillPtr, int level )
{
    m_skillPtr = skillPtr;
    m_level = level;
    m_target = skillPtr->target;
    sceVu0CopyVector( m_pos, skillPtr->tPos );
    sceVu0CopyVector( m_sp, skillPtr->tPos );
    sceVu0CopyVector( m_tPos, m_skillPtr->tPos );
    if ( level == 4 )
    {
        ccStream::GetCCSAdrs( "particle" );
    }
}

/*
================
ccUpheavalElementGenerate
================
*/
ccEffectElement *ccUpheavalElementGenerate( ccSkill *skillPtr, int level )
{
    ccEffectElement *eff;

    eff = 0;
    switch ( skillPtr->param->type & 0xfc )
    {
    case 8:
        eff = new ccIceUpheavalMngrElement( skillPtr, level );
        break;
    case 0x20:
        eff = new ccTreeUpheavalMngrElement( skillPtr, level );
        break;
    case 4:
        eff = new ccSoilUpheavalMngrElement( skillPtr, level );
        break;
    case 0x80:
        eff = new ccDarkUpheavalMngrElement( skillPtr, level );
        break;
    }
    if ( ccEffectElementManager::Instance()->Entry( eff ) == false )
    {
        delete eff;
        eff = 0;
    }
    return eff;
}

/*
================
ccSkillTornadeElementsGenerate
================
*/
ccEffectElement *ccSkillTornadeElementsGenerate( ccSkill *skillPtr, int level )
{
    ccEffectElement *eff;

    eff = new ccTornadeElement( skillPtr, level );
    if ( ccEffectElementManager::Instance()->Entry( eff ) == false )
    {
        delete eff;
        eff = 0;
    }
    return eff;
}

/*
================
ccThunderBoltElement::~ccThunderBoltElement
================
*/
ccThunderBoltElement::~ccThunderBoltElement()
{
    delete EffCmp;
    delete[] m_thunderTbl;
}

/*
================
ccThunderBoltElement::ccThunderBoltElement
================
*/
ccThunderBoltElement::ccThunderBoltElement( float *vec, int SetTime, float Ran, int num, ccEffThunderData *dat )
{
    char *CLUT;
    char *CLUTSTR;
    char *CmpStr;
    char *PlaStr;
    ccClutChunk *tempChunk;
    ccClutChunk *old;

    Num = num;
    Time = SetTime;
    BottomRange = Ran;
    EndFlg = 0;
    m_thunderTbl = new THUNDER_T[Num + 1];
    if ( dat )
    {
        DefaultScale = (int)dat->DefaultScale;
        RandScale = (int)dat->RandScale;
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
    PlaStr = "particle";
    Effccsc = ccStream::GetCCSAdrs( PlaStr );
    EffCmp = new ccClump( Effccsc, CmpStr );
    EffCmp->SetFogSw( 0 );
    EffCmp->Duplicate( 0x2000 );
    tempChunk = (ccClutChunk *)Effccsc->GetChunkAdrsF( CLUTSTR, 0 );
    old = (ccClutChunk *)Effccsc->GetChunkAdrsF( CLUT, 0 );
    EffCmp->ChangeClut( tempChunk, old );
    SetBreakPoint();
    UnitPoint();
    hoge = 0;
}

/*
================
ccThunderBoltElement::UnitPoint
================
*/
void ccThunderBoltElement::UnitPoint()
{
    THUNDER_T *tbl;
    int i;
    float B;
    float mat[4][4];

    tbl = m_thunderTbl;
    B = BottomRange / 10.0f;
    for ( i = 0; i < Num; i++ )
    {
        sceVu0UnitMatrix( mat );
        ccVu0ClearVector( tbl->spot );
        sceVu0RotMatrixZ( mat, mat, ccRandF( PI ) );
        tbl->spot[1] = BottomRange - ccRandF( B );
        sceVu0ApplyMatrix( tbl->spot, mat, tbl->spot );
        sceVu0AddVector( tbl->spot, CenterPos, tbl->spot );
        tbl++;
    }
}

/*
================
ccThunderBoltElement::SetBreakPoint
================
*/
void ccThunderBoltElement::SetBreakPoint()
{
    int i;
    THUNDER_T *tbl;

    tbl = m_thunderTbl;
    for ( i = 0; i < Num; i++ )
    {
        tbl[i].breakPoint = abs( ccRand() & 7 ) + 5;
    }
}

/*
================
ccThunderBoltElement::Draw
================
*/
void ccThunderBoltElement::Draw()
{
    int tempBre;
    int i;
    THUNDER_T *tbl;
    ccClump *thunder;
    float tempSpot[4];
    float tempSpotNew[4];
    float NewPos[4];
    float ModelRange;
    float range;
    float XRot;
    float Rot;
    float Mat[4][4];
    float ModelMat[4][4];
    float TestMat[4][4];
    float scale;
    int breakPointNum;
    int num;

    tbl = m_thunderTbl;
    thunder = EffCmp;
    num = Num;
    if ( flg )
    {
        ccParticleGenerator *gp;

        MissileSmokeGenerator[8].gLife = Time;
        if ( 350.0f > 100.0f + BottomRange )
        {
            MissileSmokeGenerator[8].gRadius = 350.0f;
        }
        else
        {
            MissileSmokeGenerator[8].gRadius = 100.0f + BottomRange;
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
    ModelRange = 200.0f;
    range = ( 1.0f / 900.0f ) * ModelRange;
    for ( i = 0; i < num; i++ )
    {
        ccVu0ClearVector( tempSpotNew );
        scale = DefaultScale + fabs( ccRandF( RandScale ) );
        sceVu0CopyVector( tempSpotNew, tbl->spot );
        breakPointNum = tbl->breakPoint;
        for ( tempBre = 0; tempBre < breakPointNum; tempBre++ )
        {
            sceVu0UnitMatrix( Mat );
            sceVu0CopyMatrix( TestMat, Mat );
            ccVu0ClearVector( NewPos );
            Mat[0][0] = scale;
            Mat[1][1] = range;
            Mat[2][2] = scale;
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
            ccSetCoordMatrix( thunder, ModelMat );
            thunder->Draw();
        }
        tbl++;
    }
    if ( hoge++ == Time )
    {
        m_delFlag = 1;
        EndFlg = 1;
        if ( flg2 )
        {
            ccParticleGenerator *gp2;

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
ccResistantShieldElement::~ccResistantShieldElement
================
*/
ccResistantShieldElement::~ccResistantShieldElement()
{
    delete m_anmShield;
}

/*
================
ccResistantShieldElement::Main
================
*/
void ccResistantShieldElement::Main()
{
    int anmEnd;
    float posP[4];
    float offset[4];
    float mat[4][4];

    if ( !( ccCheckTarget( m_targetChar ) && ( m_targetChar->condition.dead == 0 || m_targetChar->condition.dead == 1 ) ) )
    {
        m_delFlag = 1;
        return;
    }
    sceVu0CopyVector( posP, m_targetChar->posP );
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrix( mat, mat, m_dirc );
    sceVu0ApplyMatrix( offset, mat, m_offset );
    sceVu0AddVector( posP, posP, offset );
    ccTransPosP2W( m_pos, posP );
    anmEnd = m_anmShield->AnimateForward();
    m_anmShield->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
    m_anmShield->Draw();
    if ( anmEnd )
    {
        m_delFlag = 1;
    }
}

/*
================
effResistantShield
================
*/
ccEffectElement *effResistantShield( ccChar *ch, int type, int size )
{
    ccEffectElement *eff;
    int charType;
    float scale[4];

    eff = 0;
    charType = ch->base->type;
    ccVu0ClearVector( scale );
    if ( charType & 0x60 )
    {
        float s;

        s = 0.0f;
        if ( size < 0 )
        {
            size = ccCheckObjectSize( ch );
        }
        switch ( size )
        {
        case 4:
            s = 2.0f;
            break;
        case 3:
            s = 4.0f;
            break;
        case 1:
            s = 7.0f;
            break;
        }
        scale[0] = scale[1] = scale[2] = 0.5f * s;
        eff = effResistantShield( ch, type, scale );
    }
    else if ( charType & 0x80 )
    {
        float s;

        s = 0.0f;
        switch ( size )
        {
        case 4:
            s = 2.0f;
            break;
        case 3:
            s = 4.0f;
            break;
        case 1:
            s = 7.0f;
            break;
        }
        if ( s > 0.0f )
        {
            scale[0] = scale[1] = scale[2] = s;
        }
        else
        {
            scale[0] = ch->base->width;
            scale[1] = ch->base->width;
            scale[2] = 0.5f * ch->base->height;
            scale[3] = 1.0f;
            sceVu0ScaleVector( scale, scale, 0.01f );
        }
        eff = effResistantShield( ch, type, scale );
    }
    return eff;
}

/*
================
effResistantShield
================
*/
inline ccResistantShieldElement::ccResistantShieldElement( ccChar *ch, int type )
{
    ccStream *ccsc = ccStream::GetCCSAdrs( "particle" );

    if ( type < 0 )
    {
        type = 0;
    }
    else if ( type > 1 )
    {
        type = 1;
    }
    m_anmShield = new ccAnm;
    if ( type == 0 )
    {
        m_anmShield->SetAnm( ccsc, "ANM_x070", 0 );
    }
    else
    {
        m_anmShield->SetAnm( ccsc, "ANM_x069", 0 );
    }
    m_targetChar = ch;
}

ccEffectElement *effResistantShield( ccChar *ch, int type, float *scale )
{
    ccEffectElement *eff;
    ccChar *tch;
    float offset[4];
    float pos[4];
    float posP[4];
    float tposP[4];
    float dirc[4];

    if ( !( ccCheckTarget( ch ) && ( ch->condition.dead == 0 || ch->condition.dead == 1 ) ) )
    {
        return 0;
    }
    tch = ch->affectPerson;
    if ( ccCheckTarget( tch ) && !( tch->condition.dead == 0 || tch->condition.dead == 1 ) )
    {
        return 0;
    }
    eff = new ccResistantShieldElement( ch, type );
    if ( eff && ccEffectElementManager::Instance()->Entry( eff ) )
    {
        ccVu0ClearVector( offset );
        offset[1] -= 0.5f * ch->base->width;
        offset[2] = 0.5f * ch->base->height;
        sceVu0CopyVector( eff->m_offset, offset );
        sceVu0CopyVector( eff->m_scale, scale );
        sceVu0CopyVector( pos, ch->pos );
        sceVu0CopyVector( posP, ch->posP );
        sceVu0CopyVector( tposP, ch->affectPerson->posP );
        ccVu0ClearVector( dirc );
        dirc[2] = ccGetDirc( posP, tposP );
        sceVu0CopyVector( eff->m_dirc, dirc );
        ccSeOn3D( 99, pos );
    }
    else if ( eff )
    {
        delete eff;
        eff = 0;
    }
    return eff;
}

/*
================
ccEnergyGrowElement::Main
================
*/
void ccEnergyGrowElement::Main()
{
    Draw();
}

/*
================
ccLightBallElement::Draw
================
*/
void ccLightBallElement::Draw()
{
}

/*
================
ccMoveElement::Main
================
*/
void ccMoveElement::Main()
{
}


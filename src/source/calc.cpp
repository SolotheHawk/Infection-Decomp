// calc.cpp -- math helpers: Mersenne Twister random numbers, direction, distance and angle helpers, camera transparency

#include "source/calc.h"
#include <math.h>

#include "sdk/libvu0.h"
#include "system/system.h"
#include "source/player.h"
#include "source/camera.h"

// Mersenne Twister (mt19937), seeded by the old sgenrand (two 16-bit halves per word)
#define N           624
#define M           397
#define UPPER_MASK  0x80000000
#define LOWER_MASK  0x7fffffff

static unsigned long mt[N];
static int mti = N + 1;
static unsigned short lastRnd;

/*
================
sgenrand
================
*/
inline void sgenrand( unsigned long seed )
{
    int i;

    for ( i = 0; i < N; i++ )
    {
        mt[i] = seed & 0xffff0000;
        seed = 69069 * seed + 1;
        mt[i] |= ( seed & 0xffff0000 ) >> 16;
        seed = 69069 * seed + 1;
    }
    mti = N;
}

static unsigned long genrand();

/*
================
genrand
================
*/
#ifdef NON_MATCHING // 001d9620 genrand__Fv MATCH-PENDING: code exact; the static local is mag01$9 here, retail's is mag01$752 (the suffix counts the code compiled before it)
static unsigned long genrand()
{
    int kk;
    unsigned long y;
    static unsigned long mag01[2] = { 0x0, 0x9908b0df };

    if ( mti >= N )
    {
        if ( mti == N + 1 )
        {
            sgenrand( 4352 );
        }
        for ( kk = 0; kk < N - M; kk++ )
        {
            y = ( mt[kk] & UPPER_MASK ) | ( mt[kk + 1] & LOWER_MASK );
            mt[kk] = mt[kk + M] ^ ( y >> 1 ) ^ mag01[y & 0x1];
        }
        for ( ; kk < N - 1; kk++ )
        {
            y = ( mt[kk] & UPPER_MASK ) | ( mt[kk + 1] & LOWER_MASK );
            mt[kk] = mt[kk + ( M - N )] ^ ( y >> 1 ) ^ mag01[y & 0x1];
        }
        y = ( mt[N - 1] & UPPER_MASK ) | ( mt[0] & LOWER_MASK );
        mt[N - 1] = mt[M - 1] ^ ( y >> 1 ) ^ mag01[y & 0x1];
        mti = 0;
    }
    y = mt[mti++];
    y ^= y >> 11;
    y ^= ( y << 7 ) & 0x9d2c5680;
    y ^= ( y << 15 ) & 0xefc60000;
    y ^= y >> 18;
    return y;
}
#endif

/*
================
ccInitRand
================
*/
#ifdef NON_MATCHING // 001d9900 ccInitRand__Fv MATCH-PENDING: byte-exact only with "& 0x1f" on the loop condition (retail masks the sltu result with 0x1f); source for that mask not found
void ccInitRand()
{
    int i;

    sgenrand( 4352 );
    for ( i = 0; ( (unsigned int)i < ccSys->count ) & 0x1f; i++ )
    {
        ccRand();
        ccRandS();
    }
}
#endif

/*
================
ccRand
================
*/
int ccRand()
{
    int rnd;

    rnd = genrand();
    return rnd;
}

/*
================
ccRandF
================
*/
float ccRandF()
{
    return (int)genrand() / 4294967296.0f;
}

/*
================
ccRandF
================
*/
float ccRandF( float sc )
{
    int rnd;

    rnd = genrand();
    return sc * ( rnd / 2147483648.0 );
}

/*
================
ccRandF
================
*/
float ccRandF( float sc, float abs )
{
    float ret;
    int rnd;

    rnd = genrand();
    ret = sc * ( rnd / 2147483648.0 );
    if ( ret < 0 )
    {
        if ( ret < -abs )
        {
            ret = -abs;
        }
    }
    else if ( ret > abs )
    {
        ret = abs;
    }
    return ret;
}

/*
================
ccRandS
================
*/
#ifdef NON_MATCHING // 001d9c10 ccRandS__Fv OPEN: retail has dsll32/dsra32 after the sra (int widened and narrowed), and loads lastRnd with lhu; this body differs in those 3 words
short ccRandS()
{
    int r;

    r = ( lastRnd ^ 0x1100 ) - 25939;
    r &= 0xffff;
    lastRnd = r << 2 | r >> 14;
    return lastRnd;
}
#endif

/*
================
ccGetDirc0
================
*/
float ccGetDirc0( float *pos0, float *pos1 )
{
    struct S
    {
        short deg;
        float dx;
        float dy;
        float rad;
    };
    S *s;
    float dirc;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    s->dx = pos1[0] - pos0[0];
    s->dy = pos1[1] - pos0[1];
    s->rad = atan2f( s->dy, s->dx );
    s->deg = RAD2DEG( s->rad );
    dirc = DEG2RAD( s->deg + 16384 );
    ccSys->spadAdrs = (unsigned int)s;
    return dirc;
}

/*
================
ccGetDirc
================
*/
float ccGetDirc( float *pos0, float *pos1 )
{
    struct S
    {
        float dx;
        float dy;
        float rad;
        float unk_0c;
    };
    S *s;
    float dirc;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    s->dx = pos1[0] - pos0[0];
    s->dy = pos1[1] - pos0[1];
    s->rad = atan2f( s->dy, s->dx );
    dirc = s->rad + PI / 2;
    if ( dirc > PI )
    {
        dirc -= PI * 2;
    }
    if ( dirc < -PI )
    {
        dirc += PI * 2;
    }
    ccSys->spadAdrs = (unsigned int)s;
    return dirc;
}

/*
================
ccGetDist
================
*/
float ccGetDist( float *pos0, float *pos1 )
{
    struct S
    {
        sceVu0FVECTOR unk_00;
        sceVu0FVECTOR diff;
    };
    S *s;
    float dist;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    sceVu0SubVector( s->diff, pos1, pos0 );
    s->diff[2] = 0.0f;
    s->diff[3] = 1.0f;
    dist = sqrtf( sceVu0InnerProduct( s->diff, s->diff ) );
    ccSys->spadAdrs = (unsigned int)s;
    return dist;
}

/*
================
ccGetDist3D
================
*/
float ccGetDist3D( float *pos0, float *pos1 )
{
    struct S
    {
        sceVu0FVECTOR unk_00;
        sceVu0FVECTOR diff;
    };
    S *s;
    float dist;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    sceVu0SubVector( s->diff, pos1, pos0 );
    s->diff[3] = 1.0f;
    dist = sqrtf( sceVu0InnerProduct( s->diff, s->diff ) );
    ccSys->spadAdrs = (unsigned int)s;
    return dist;
}

/*
================
ccGetDircChg
================
*/
#ifdef NON_MATCHING // 001d9eb0 ccGetDircChg__Fssi OPEN: 5 words differ: retail keeps the sign-extended difference and ld in a0, this body puts the difference in v0 and hoists nothing else
short ccGetDircChg( short nd, short td, int param )
{
    long rd;
    long ld;
    long fd;
    long hd;
    long d;

    rd = td - nd;
    if ( rd == 0 )
    {
        return 0;
    }
    ld = ( rd & 0xffff ) << 4;
    fd = 0x100000;
    hd = 0x80000;
    if ( ld > hd )
    {
        ld = fd - ld;
        fd = 1;
    }
    else
    {
        fd = 0;
    }
    d = ld;
    switch ( param & 0xf0000 )
    {
    case 0:
        d = ld / (unsigned short)param;
        if ( d == 0 )
        {
            d = 1;
        }
        break;
    case 1:
        if ( ld < 1024 )
        {
            d = 0;
        }
        else
        {
            d = ld / (unsigned short)param;
            if ( d == 0 )
            {
                d = 1;
            }
        }
        break;
    case 2:
        if ( ld < 1024 )
        {
            d = ld >> 4;
        }
        else
        {
            d = ld / (unsigned short)param;
            if ( d == 0 )
            {
                d = 1;
            }
        }
        break;
    }
    if ( d > 24576 )
    {
        d = 24576;
    }
    if ( fd )
    {
        d = -d;
    }
    return d;
}
#endif

/*
================
ccGetDircChgF
================
*/
float ccGetDircChgF( float nd, float td, int param )
{
    short deg1;
    short deg0;

    deg0 = RAD2DEG( nd );
    deg1 = RAD2DEG( td );
    deg0 = ccGetDircChg( deg0, deg1, param );
    return DEG2RAD( deg0 );
}

/*
================
ccSetDirc
================
*/
void ccSetDirc( float *ndp, float td, int param )
{
    short deg1;
    short deg0;
    float nd;

    deg0 = RAD2DEG( *ndp );
    deg1 = RAD2DEG( td );
    deg0 += ccGetDircChg( deg0, deg1, param );
    nd = DEG2RAD( deg0 );
    *ndp = nd;
}

/*
================
ccSetRad
================
*/
void ccSetRad( float *ndp, float td, float param )
{
    int flg;
    float hd;
    float d;
    float nd;

    nd = *ndp;
    if ( param > 1.0f )
    {
        param = 1.0f;
    }
    if ( param < -1.0f )
    {
        param = -1.0f;
    }
    if ( param < 0.0f )
    {
        td += PI;
        if ( td > PI )
        {
            td -= PI * 2;
        }
        if ( td < -PI )
        {
            td += PI * 2;
        }
        param = -param;
        d = td - nd;
        hd = PI;
        if ( d > hd )
        {
            d = PI * 2 - d;
            flg = 1;
        }
        else if ( d < -hd )
        {
            d = PI * 2 + d;
            flg = 0;
        }
        else
        {
            flg = 0;
        }
        d *= param;
        if ( flg )
        {
            d = -d;
        }
        td = nd + d;
        if ( td > PI )
        {
            td -= PI * 2;
        }
        if ( td < -PI )
        {
            td += PI * 2;
        }
        param = 1.0f;
    }
    if ( nd < 0.0f )
    {
        nd += PI * 2;
    }
    if ( td < 0.0f )
    {
        td += PI * 2;
    }
    d = td - nd;
    if ( d != 0.0f )
    {
        hd = PI;
        if ( d > hd )
        {
            d = PI * 2 - d;
            flg = 1;
        }
        else if ( d < -hd )
        {
            d = PI * 2 + d;
            flg = 0;
        }
        else
        {
            flg = 0;
        }
        d *= param;
        if ( flg )
        {
            d = -d;
        }
        nd = *ndp + d;
        if ( nd > PI )
        {
            nd -= PI * 2;
        }
        if ( nd < -PI )
        {
            nd += PI * 2;
        }
        *ndp = nd;
    }
}

/*
================
ccSetRadDisperse
================
*/
#ifdef NON_MATCHING // 001da4a0 ccSetRadDisperse__FPff MATCH-PENDING: byte-exact only with the unrecorded float temp r (retail converts the double product to float twice); the inlined ccRandF does not reproduce it
void ccSetRadDisperse( float *nrp, float dsp )
{
    float nr;
    float r;
    int rnd;

    nr = *nrp;
    rnd = genrand();
    r = dsp * ( rnd / 2147483648.0 );
    nr += r;
    if ( nr > PI )
    {
        nr -= PI * 2;
    }
    if ( nr < -PI )
    {
        nr += PI * 2;
    }
    *nrp = nr;
}
#endif

/*
================
ccSetDist
================
*/
void ccSetDist( float *ndp, float td, float param )
{
    float d;
    float nd;

    nd = *ndp;
    d = td - nd;
    if ( d )
    {
        d *= param;
        nd += d;
        *ndp = nd;
    }
}

/*
================
ccGetDircPL
================
*/
float ccGetDircPL( float *pos )
{
    struct S
    {
        float dx;
        float dy;
        float dz;
        float rad;
    };
    S *s;
    float dirc;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    ccTransPosW2P( (float *)s, pos );
    s->dx *= -1.0f;
    s->dy *= -1.0f;
    s->dz = 0.0f;
    dirc = atan2f( s->dy, s->dx ) + PI / 2;
    if ( dirc > PI )
    {
        dirc -= PI * 2;
    }
    if ( dirc < -PI )
    {
        dirc += PI * 2;
    }
    ccSys->spadAdrs = (unsigned int)s;
    return dirc;
}

/*
================
ccCheckCameraDeg
================
*/
int ccCheckCameraDeg( float *pos, short pdeg )
{
    struct S
    {
        sceVu0FVECTOR wpos;
        sceVu0FVECTOR campos;
        sceVu0FVECTOR camview;
        float rad0;
        float rad1;
        short deg0;
        short deg1;
        short dd;
        short unk_3e;
    };
    S *s;
    int ret;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    sceVu0CopyVector( s->wpos, pos );
    sceVu0CopyVector( s->campos, activeCamPtr->pos );
    sceVu0CopyVector( s->camview, activeCamPtr->view );
    ccTransPosW2P( s->campos, s->campos );
    ccTransPosW2P( s->camview, s->camview );
    ccTransPosW2P( s->wpos, pos );
    s->rad0 = atan2f( s->wpos[1] - s->campos[1], s->wpos[0] - s->campos[0] );
    s->deg0 = RAD2DEG( s->rad0 );
    s->rad1 = atan2f( s->camview[1] - s->campos[1], s->camview[0] - s->campos[0] );
    s->deg1 = RAD2DEG( s->rad1 );
    s->dd = s->deg0 - s->deg1 + pdeg;
    if ( s->dd > 0 && s->dd < pdeg * 2 )
    {
        ret = 1;
    }
    else
    {
        ret = 0;
    }
    ccSys->spadAdrs = (unsigned int)s;
    return ret;
}

/*
================
ccGetCameraTransparency
================
*/
float ccGetCameraTransparency( float *pos, float lw, float lh, float farDist, float farTrans )
{
    int near;

    near = 0;
    return ccGetCameraTransparency( pos, lw, lh, farDist, farTrans, near );
}

/*
================
ccGetCameraTransparency
================
*/
float ccGetCameraTransparency( float *pos, float lw, float lh, float farDist, float farTrans, int &near )
{
    struct S
    {
        sceVu0FVECTOR pos;
        sceVu0FVECTOR campos;
        float dist;
        float size;
        float nearBegin;
        float nearEnd;
    };
    S s0;
    S *s;
    float trans;

    s = &s0;
    ccTransPosW2P( s->pos, pos );
    ccTransPosW2P( s->campos, activeCamPtr->pos );
    s->dist = ccGetDist3D( s->pos, s->campos );
    s->nearBegin = 8192 - activeCamPtr->deg[1];
    s->nearBegin /= 8192.0f;
    s->nearEnd = 1.0f - s->nearBegin;
    s->size = lw * s->nearBegin + lh * s->nearEnd;
    if ( s->size < 180.0f )
    {
        s->size = 180.0f;
    }
    s->nearEnd = 1.25f * s->size;
    if ( near == 0 && s->dist < s->nearEnd )
    {
        near = 1;
        s->nearBegin = 0.8f * s->size;
        if ( s->dist - s->nearBegin <= 0.0f )
        {
            trans = 0.0f;
        }
        else
        {
            trans = ( s->dist - s->nearBegin ) / ( s->nearEnd - s->nearBegin );
        }
    }
    else if ( farDist > 0.0f && s->dist > farDist )
    {
        near = 0;
        s->nearBegin = s->dist - farDist;
        if ( s->nearBegin > farTrans )
        {
            trans = 0.0f;
        }
        else
        {
            trans = ( farTrans - s->nearBegin ) / farTrans;
        }
    }
    else
    {
        near = 0;
        trans = 1.0f;
    }
    return trans;
}

/*
================
RAD2DEG
================
*/
#ifdef NON_MATCHING // 001dab50 RAD2DEG__Ff OPEN: retail keeps the short result in a stack slot (sh/lh 30(sp)) with a 32-byte frame; no spelling found that spills it without a second fptosi call
short RAD2DEG( float r )
{
    float t;
    short result;

    t = 32768.0f * ( PI + r ) / PI - 32768.0f;
    result = (int)t;
    return result;
}
#endif

/*
================
DEG2RAD
================
*/
#ifdef NON_MATCHING // 001dabb0 DEG2RAD__Fs OPEN: retail spills the short parameter copy to 14(sp) and reloads it (16-byte frame); this body is frameless
float DEG2RAD( short d )
{
    float result;

    result = PI * d / 32768.0f;
    return result;
}
#endif


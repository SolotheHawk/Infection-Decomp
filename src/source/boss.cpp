// boss.cpp -- ccBoss: the base class of the boss characters, its after-image
// effects, stage effects and the boss skill damage

#include "source/boss.h"
#include "source/boss01.h"
#include "source/calc.h"
#include "source/camera.h"
#include "source/party.h"
#include "source/player.h"
#include "source/skill.h"
#include "source/sndlib.h"
#include "source/boss02.h"
#include "source/boss03.h"
#include "source/boss04.h"
#include "source/boss05.h"
#include "source/boss06.h"
#include "source/boss07.h"
#include "source/boss08.h"
#include "source/bosscam.h"
#include "source/bosseff.h"
#include "source/eventarea.h"
#include "source/evmng.h"
#include "source/filelib.h"
#include "source/gamectrl.h"
#include "source/kyvia01.h"
#include "source/kyvia02.h"
#include "source/kyvia03.h"
#include "source/kyvia04.h"
#include "source/menu.h"
#include "source/world_man.h"
#include "system/fade.h"
#include "system/syslayer.h"
#include "system/sysview.h"
#include "system/sysdrawenv.h"
#include <math.h>
#include <string.h>

#include "system/system.h"
#include "system/thread.h"

// the boss models of each fight; the empty slots are the unused fights
static ccFileList bossFileList[16] =
{
    { 14, "X11.CCS" },
    { 14, "X21.CCS" },
    { 14, "X31.CCS" },
    { 14, "X41.CCS" },
    { 14, "X51.CCS" },
    { 14, "X61.CCS" },
    { 14, "X71.CCS" },
    { 14, "X81.CCS" },
    { 0, "NULL" },
    { 0, "NULL" },
    { 0, "NULL" },
    { 0, "NULL" },
    { 14, "X01.CCS" },
    { 14, "X02.CCS" },
    { 14, "X03.CCS" },
    { 14, "X04.CCS" },
};

static ccFileList bossEffect = { 14, "XEFFECT.CCS" };

// the thread of each fight
static void ( *bossFunc[16] )( ccTscb * ) =
{
    ccThBoss01, ccThBoss02, ccThBoss03, ccThBoss04,
    ccThBoss05, ccThBoss06, ccThBoss07, ccThBoss08,
    0, 0, 0, 0,
    ccThKyvia01, ccThKyvia02, ccThKyvia03, ccThKyvia04,
};

static void bossAffectFunc( ccChar *ch );

/*
================
ccSetFileListBoss
================
*/
void ccSetFileListBoss( int bn )
{
    ccAddFileListOne( &bossFileList[bn] );
    ccAddFileListOne( &bossEffect );
}

/*
================
ccBossEntryStart
================
*/
ccTscb *ccBossEntryStart( int bn )
{
    ccTscb *tscb;

    ccStartThread( ccThBossEffect, 66, 2048 );
    tscb = ccStartThread( (void (*)( void * ))bossFunc[bn], 66, 4096 );
    tscb->param[0] = 0;
    return tscb;
}

// invented name: copies four floats through registers (retail inlines it where a
// vector is copied member by member)
static inline void ccCopyVector4( float *d, float *s )
{
    float x = s[0];
    float y = s[1];
    float z = s[2];
    float w = s[3];

    d[0] = x;
    d[1] = y;
    d[2] = z;
    d[3] = w;
}

/*
================
ccBossAfterImageManager::ccBossAfterImageManager
================
*/
ccBossAfterImageManager::ccBossAfterImageManager()
{
    int i;

    bInitialized = 0;
    blendType = 0;
    m_setPreDrawCB = 0;
    for ( i = 0; i < 256; i++ )
    {
        afterImgs[i].m_mngr = this;
    }
}

/*
================
ccBossAfterImageManager::~ccBossAfterImageManager
================
*/
ccBossAfterImageManager::~ccBossAfterImageManager()
{
    Release();
}

/*
================
ccBossAfterImageManager::EntryAfterImageAnm
================
*/
#ifdef NON_MATCHING // 0045b460 EntryAfterImageAnm__23ccBossAfterImageManagerFP5ccAnmP17ENTRYAFTERIMAGE_TPfPf OPEN: 48 of 79 words, register/schedule: retail zero-fills the default ENTRYAFTERIMAGE_T (color -1) before setting its fields, as ccBossAfterImageEx's constructor does; no spelling found short of a constructor on the struct, which reaches every unit
ccBossAfterImageEx *ccBossAfterImageManager::EntryAfterImageAnm( ccAnm *a, ENTRYAFTERIMAGE_T *eai, float *p, float *d )
{
    ENTRYAFTERIMAGE_T t;
    int i;
    ccBossAfterImageEx *img;
    int newImage;
    int m;

    m = maxAfterImgs;
    newImage = -1;
    img = afterImgs;
    for ( i = 0; i < m; i++ )
    {
        if ( !img->m_bDrawing )
        {
            newImage = i;
            break;
        }
        img++;
    }
    if ( newImage == -1 )
    {
        return 0;
    }
    if ( eai )
    {
        img->Init( a, p, d, eai, 0 );
    }
    else
    {
        t.color = 0x505000;
        t.colorAlpha = 100.0f;
        t.colorSpd = 0.0f;
        t.maxFrame = 40.0f;
        t.transparency = 1.0f;
        t.transSpd = -0.0125f;
        ccVu0ClearVector( t.ss );
        ccVu0ClearVector( t.es );
        t.scaleTime = 0.0f;
        img->Init( a, p, d, &t, 0 );
    }
    return img;
}
#endif

/*
================
ccBossAfterImageManager::Release
================
*/
void ccBossAfterImageManager::Release()
{
    maxAfterImgs = 0;
    bInitialized = 0;
}

/*
================
ccBossAfterImageEx::ccBossAfterImageEx
================
*/
ccBossAfterImageEx::ccBossAfterImageEx()
{
    m_eai.color = -1;
    m_eai.colorAlpha = 0;
    m_eai.colorSpd = 0;
    m_eai.maxFrame = 0;
    m_eai.transparency = 0;
    m_eai.transSpd = 0;
    ccVu0ClearVector( m_eai.ss );
    ccVu0ClearVector( m_eai.es );
    m_eai.scaleTime = 0;
    m_bDrawing = 0;
    m_mngr = 0;
    ccVu0ClearVector( m_pos );
    ccVu0ClearVector( m_dirc );
    memset( &m_eai, 0, sizeof( m_eai ) );
}

/*
================
ccBossAfterImageEx::~ccBossAfterImageEx
================
*/
ccBossAfterImageEx::~ccBossAfterImageEx()
{
    Release();
}

/*
================
ccBossAfterImageEx::Init
================
*/
void ccBossAfterImageEx::Init( ccAnm *l_anm, float *p, float *d, ENTRYAFTERIMAGE_T *eai, unsigned int  )
{
    ccAnm *anm;
    int anmEnd;

    anm = &m_anm;
    Release();
    m_bDrawing = 1;
    anm->SetAnm( l_anm->anmChunk, 0 );
    if ( l_anm->frameNow == 0 )
    {
        anm->Animate();
    }
    else
    {
        anmEnd = anm->_AnimateFrame( l_anm->frameNow << 8 );
        if ( anmEnd )
        {
            anm->SetAnm( l_anm->anmChunk, 0 );
            anm->_AnimateFrame( ( l_anm->anmChunk->frameMax - 1 ) << 8 );
        }
    }
    if ( m_mngr->blendType != -1 )
    {
        anm->SetBlendType( m_mngr->blendType );
    }
    m_preDrawCB = m_mngr->m_setPreDrawCB;
    m_eai.color = eai->color;
    m_eai.colorAlpha = eai->colorAlpha;
    m_eai.colorSpd = eai->colorSpd;
    m_eai.maxFrame = eai->maxFrame;
    m_eai.transparency = eai->transparency;
    m_eai.transSpd = eai->transSpd;
    ccCopyVector4( m_eai.ss, eai->ss );
    ccCopyVector4( m_eai.es, eai->es );
    m_eai.scaleTime = eai->scaleTime;
    sceVu0CopyVector( m_pos, p );
    sceVu0CopyVector( m_dirc, d );
    sceVu0CopyVector( m_scale, m_eai.ss );
    if ( eai->scaleTime <= 0.0f )
    {
        m_scale[0] = m_scale[1] = m_scale[2] = 1.0f;
    }
    SetMatrix_PosRotZYXScale( p, d, m_scale );
}

/*
================
ccBossAfterImageEx::Release
================
*/
void ccBossAfterImageEx::Release()
{
    m_bDrawing = 0;
    ccVu0ClearVector( m_pos );
    ccVu0ClearVector( m_dirc );
    memset( &m_eai, 0, sizeof( m_eai ) );
}

/*
================
ccBossAfterImageEx::Draw
================
*/
#ifdef NON_MATCHING // 0045b980 Draw__18ccBossAfterImageExFv OPEN: 5 of 219 words, register/schedule: the manager (v1) and the shadow packet (v0) take other registers around the ccDrawEnv::active load
int ccBossAfterImageEx::Draw()
{
    ccAnm *anm;
    ccBossAfterImageManager *mngr;
    int i;
    float ss[4];
    float es[4];
    float s[4];
    float sv[4];
    float maxFrame;
    float colorAlpha;
    float colorSpd;
    float transparency;
    float transSpd;
    float scaleTime;
    unsigned int color;
    ENTRYAFTERIMAGE_T *eai;

    if ( !m_bDrawing )
    {
        return 0;
    }
    eai = &m_eai;
    color = eai->color;
    maxFrame = eai->maxFrame;
    colorAlpha = eai->colorAlpha;
    colorSpd = eai->colorSpd;
    transparency = eai->transparency;
    transSpd = eai->transSpd;
    scaleTime = eai->scaleTime;
    sceVu0CopyVector( ss, eai->ss );
    sceVu0CopyVector( es, eai->es );
    maxFrame -= 1.0f;
    if ( maxFrame <= 0.0f )
    {
        maxFrame = 0.0f;
    }
    if ( colorSpd != 0.0f )
    {
        colorAlpha += colorSpd;
        if ( colorAlpha < 0.0f )
        {
            colorAlpha = 0.0f;
        }
        if ( colorAlpha > 100.0f )
        {
            colorAlpha = 100.0f;
        }
    }
    transparency += transSpd;
    if ( transparency <= 0.0f )
    {
        transparency = 0.0f;
        m_bDrawing = 0;
    }
    if ( transparency >= 1.0f )
    {
        transparency = 1.0f;
        m_bDrawing = 0;
    }
    if ( scaleTime > 0.0f )
    {
        sceVu0SubVector( sv, es, ss );
        sceVu0ScaleVector( sv, sv, 1.0f / scaleTime );
        sceVu0CopyVector( s, m_scale );
        sceVu0AddVector( s, s, sv );
        for ( i = 0; i < 3; i++ )
        {
            if ( fabs( s[i] ) > fabs( es[i] ) )
            {
                s[i] = es[i];
            }
        }
        sceVu0CopyVector( m_scale, s );
    }
    if ( color != -1 )
    {
        ccDrawEnv::active->SetFogBlend( colorAlpha, color );
    }
    mngr = m_mngr;
    ccDrawEnv::active->shadowPacket = worldman->shadow;
    ccDrawEnv::active->shadowLength = mngr->m_shadowLength;
    ccDrawEnv::active->shadowAlpha = 0;
    anm = &m_anm;
    anm->localtp = transparency;
    anm->SetMatrix_PosRotZYXScale( m_pos, m_dirc, m_scale );
    if ( m_preDrawCB )
    {
        m_preDrawCB( anm );
    }
    anm->Draw();
    if ( color != -1 )
    {
        ccDrawEnv::active->ResetFogBlend();
    }
    eai->maxFrame = maxFrame;
    eai->colorAlpha = colorAlpha;
    eai->transparency = transparency;
    return 1;
}
#endif

/*
================
ccBoss::ccBoss
================
*/
#ifdef NON_MATCHING // 0045bcf0 __ct__6ccBossFv OPEN: 1 of 243 words, register/schedule: the inlined ccBossAfterImageManager loop adds its base as addu v0,s0,v0 where the out-of-line copy has addu v0,v0,s0
ccBoss::ccBoss()
{
    int i;

    ccVu0ClearVector( targetPos );
    moveSpd = 0;
    moveVector[0] = 0;
    moveVector[1] = 0;
    moveVector[2] = 0;
    moveVector[3] = 0;
    actNum = 0;
    actProccess = 0;
    actCount = 0;
    actForbid = 0;
    anmStatus = 0;
    stopCount = 0;
    stop = 0;
    lockPlayer = 0;
    OnExit();
    OffDraw();
    OffBodyHit();
    OffCheatHP();
    stageSW = 0;
    effSW = 0;
    bossCamSW = 0;
    master = 0;
    for ( i = 0; i < 4; i++ )
    {
        slaveNum[i] = 0;
        slaveCtrl[i] = 0;
    }
    affectFunc = bossAffectFunc;
    m_bUseAfterImage = 0;
    useBossEffect = 0;
    ccscEff = ccStream::GetCCSAdrs( "xeffect" );
    bossCam = 0;
    stageLayer = 0;
    scStageFade = 0;
    useStageEff = 0;
    bStageEffFlag = 0;
    bossBlur = &_g_bossEffManager->m_blur;
    m_stopTime = 0;
    m_stopCounter = 0;
    epitaph = 0;
    waitPatNum = -2;
    SetPatternTbl( 0 );
    patIndex = 0;
    patNum = 13;
    menuForbid = 0;
    sceVu0CopyVector( dashPos, pos );
    sceVu0CopyVector( dashPrevPos, pos );
    m_bEraseTarget = 0;
    m_bBodyHitOnErase = 0;
    ccVu0ClearVector( actPos );
    ccVu0ClearVector( actDirc );
    bReserveForbidMenu = 0;
    bReserveForbidChatExcept = 0;
}
#endif

/*
================
ccBoss::~ccBoss
================
*/
ccBoss::~ccBoss()
{
    if ( useStageEff )
    {
        delete stageLayer;
        delete scStageFade;
    }
    if ( bossCam )
    {
        delete bossCam;
        bossCam = 0;
        ccIBossEff::cmn_bossCam = 0;
    }
    UnlockPlayer();
    ReleaseAfterImage();
}

/*
================
ccBoss::Main
================
*/
#ifdef NON_MATCHING // 0045c270 Main__6ccBossFv OPEN: 122 of 216 words, control flow: bReserveForbidMenu tests are value-materialised in retail, slti at-form at stopCount
void ccBoss::Main()
{
    int i;
    ccChar *ch;

    if ( !exit )
    {
        CalcReal( 0 );
        CalcTargetInfo();
        ccTransPosW2P( centerPosP, centerPos );
        centerDist = ccGetDist( posP, centerPosP );
        centerDirc = ccGetDirc( posP, centerPosP );
        if ( stop )
        {
            stopCount++;
            if ( stopCount >= 61 )
            {
                stopCount = 0;
                stop = 0;
            }
            moveSpd = 0;
        }
        else
        {
            stopCount = 0;
        }
        Think();
        Action();
        if ( lockPlayer )
        {
            for ( i = 0; i < 3; i++ )
            {
                ch = ccPartyManager.memberChar[i];
                if ( ccCheckTarget( ch ) )
                {
                    ch->EntryAffect( this, 5, 32767, 0, 0 );
                }
            }
            if ( bReserveForbidMenu == 1 )
            {
                if ( ccMenu->forbid == 0 )
                {
                    if ( ccMenu->CheckMenuType() == -1 )
                    {
                        ccMenu->forbid = 1;
                        if ( bReserveForbidChatExcept )
                        {
                            ccMenu->forbidChatExcept = 1;
                        }
                        bReserveForbidMenu = 0;
                        bReserveForbidChatExcept = 0;
                    }
                }
            }
        }
        else
        {
            if ( bReserveForbidMenu == -1 )
            {
                if ( ccMenu->CheckMenuType() == -1 )
                {
                    ccMenu->forbid = 0;
                    ccMenu->forbidChatExcept = 0;
                    bReserveForbidMenu = 0;
                    bReserveForbidChatExcept = 0;
                }
            }
        }
        Move();
        if ( bossCam )
        {
            if ( bossCamSW )
            {
                bossCam->CamMain();
            }
        }
        if ( stageSW )
        {
            DrawStageEffect();
        }
        if ( drawSW )
        {
            PreDrawAnm();
            Draw();
            DrawAfterImages();
        }
        Slave();
        condition.hold = 0;
    }
}
#endif

/*
================
ccBoss::Move
================
*/
void ccBoss::Move()
{
    float spd;

    ccTransPosW2P( posP, pos );
    spd = moveSpd;
    if ( spd != 0.0f )
    {
        posP[0] += spd * sinf( moveDirc );
        posP[1] -= spd * cosf( moveDirc );
    }
    sceVu0AddVector( posP, posP, moveVector );
    ccTransPosP2W( pos, posP );
    bodyHit.SetHitSW( bodyHitSW );
    if ( bodyHitSW )
    {
        sceVu0CopyVector( bodyHit.pos, pos );
        if ( bodyHit.CollisionDetection() )
        {
            bodyHit.offset[2] = 0;
            sceVu0AddVector( pos, pos, bodyHit.offset );
            sceVu0AddVector( posP, posP, bodyHit.offset );
            sceVu0CopyVector( bodyHit.pos, pos );
        }
    }
}

/*
================
ccBoss::Affect
================
*/
#ifdef NON_MATCHING // 0045c730 Affect__6ccBossFv OPEN: 231 of 235 words, size/frame: retail keeps a fifth saved register (s3, a sign-extended copy of the damage that ccEntryFlyFontNew, the p0 < 0 test and the cheatHP branch use while the other branch reads s2), which suggests a short-parameter inline helper; the switch chain itself matches
void ccBoss::Affect()
{
    short p0;
    short mhp;
    short hp;

    if ( affectType != 21 )
    {
        if ( actForbid == 2 || lockPlayer )
        {
            return;
        }
    }
    hp = HP;
    mhp = maxHP;
    p0 = affectParam[0];
    switch ( affectType )
    {
    case 1:
    case 3:
        if ( checkPartyAnnihilation() || compulsionGameOver )
        {
            break;
        }
        ccEntryFlyFontNew( 2, p0, pos, this, 1.0f, 1.0f );
        if ( p0 < 0 )
        {
            break;
        }
        ccHitMarkDisp( this, affectPerson );
        if ( cheatHP )
        {
            hp = hp - p0 / 10;
            if ( hp < mhp / 2 )
            {
                hp = mhp / 2;
            }
        }
        else
        {
            hp = hp - p0;
        }
        if ( hp <= 0 )
        {
            hp = 0;
            ccClearSpcCondition();
            ClearCondition();
            ChangeAction( 14, 2, 4 );
        }
        else if ( affectType == 1 )
        {
            ChangeAction( ( ccSys->count & 1 ) ? 1 : 2, 0, 4 );
        }
        HP = hp;
        break;
    case 7:
    case 9:
        ccEntryFlyFontNew( 20, p0, pos, this, 1.0f, 1.0f );
        hp = hp + p0;
        if ( hp > mhp )
        {
            hp = mhp;
        }
        HP = hp;
        break;
    case 13:
        ChangeAction( 11, 2, 4 );
        affectType = 0;
        break;
    case 21:
        HP = maxHP = mhp / 10;
        ( (ccBossParam *)personality )->PP = -1;
        ( (ccBossParam *)personality )->PPcount = 0;
        break;
    case 5:
        stop = 1;
        break;
    case 6:
        stop = 0;
        break;
    case 2:
    case 4:
    case 8:
    case 10:
    case 20:
    case 0:
        break;
    }
}
#endif

/*
================
ccBoss::ExecPatternIndex
================
*/
#ifdef NON_MATCHING // 0045cad0 ExecPatternIndex__6ccBossFPii OPEN: 8 of 430 words, register/schedule: retail loads the constant 1 for the wrap-around index into v1 before the moveSpd store and moves it in the branch; compiled loads it in the branch
int ccBoss::ExecPatternIndex( int *patTbl, int index )
{
    int _index;
    int pattern;
    int id;
    ccChar *lastChar;
    int i;
    ccChar *ch;
    sceVu0FVECTOR tp;
    sceVu0FMATRIX mat;
    sceVu0FVECTOR offset;

    _index = index;
    pattern = patTbl[index++];
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    if ( pattern == -1 )
    {
        index = 1;
        pattern = patTbl[0];
    }
    patNum = pattern;
    switch ( pattern )
    {
    case 2:
        id = patTbl[index++];
        if ( id == -1 && checkPartyAnnihilation() == 0 )
        {
            id = 30;
        }
        m_stopTime = id;
        m_stopCounter = 0;
        if ( !CheckEpitaph() )
        {
            ChangeAction( 0, 3, 4 );
        }
        else
        {
            ChangeAction( 12, 3, 4 );
        }
        break;
    case 4:
        ChangeAction( 18, 3, 4 );
        break;
    case 3:
        ChangeAction( 16, 3, 4 );
        break;
    case 7:
        ChangeAction( 8, 3, 4 );
        break;
    case 5:
        ChangeAction( 17, 3, 4 );
        break;
    case 6:
        ccVu0ClearVector( offset );
        offset[0] = patTbl[index++];
        sceVu0UnitMatrix( mat );
        sceVu0RotMatrixZ( mat, mat, centerDirc );
        sceVu0RotMatrixZ( mat, mat, -1.5707964f );
        sceVu0ApplyMatrix( offset, mat, offset );
        sceVu0AddVector( tp, offset, posP );
        ccTransPosP2W( tp, tp );
        sceVu0CopyVector( dashPos, tp );
        sceVu0CopyVector( dashPrevPos, pos );
        ChangeAction( 7, 3, 1 );
        break;
    case 8:
        if ( !CheckEpitaph() )
        {
            ChangeAction( 0, 3, 4 );
        }
        else
        {
            ChangeAction( 12, 3, 4 );
        }
        break;
    case 9:
    case 11:
    {
        int id;
        int ttype;

        ttype = patTbl[index++];
        id = patTbl[index++];
        if ( pattern == 9 )
        {
            targetChar = SelectTarget( ttype, 999999.0f );
            if ( !ccCheckTarget( targetChar ) || targetChar->condition.dead != 0 )
            {
                ExecPattern( 2, 30, 0, 0 );
                return _index;
            }
            CalcTargetInfo();
        }
        ccItemSkillRequest( this, pattern == 9 ? targetChar : this, id, 0 );
        ExecPattern( 2, 30, 0, 0 );
        break;
    }
    case 12:
        id = patTbl[index++];
        lastChar = 0;
        for ( i = 0; i < 3; i++ )
        {
            ch = ccPartyManager.memberChar[i];
            if ( ccCheckTarget( ch ) && ch->condition.dead == 0 )
            {
                lastChar = ch;
            }
        }
        for ( i = 0; i < 3; i++ )
        {
            ch = ccPartyManager.memberChar[i];
            if ( ch != lastChar && ccCheckTarget( ch ) && ch->condition.dead == 0 )
            {
                ccItemSkillRequest( this, ch, id, 0 );
            }
        }
        if ( ccCheckTarget( lastChar ) && lastChar->condition.dead == 0 )
        {
            ccItemSkillRequest( this, lastChar, id, 1 );
        }
        ExecPattern( 2, -2, 0, 0 );
        break;
    default:
        if ( !CheckEpitaph() )
        {
            ChangeAction( 0, 1, 4 );
        }
        else
        {
            ChangeAction( 12, 3, 4 );
        }
        break;
    }
    return index;
}
#endif

/*
================
ccBoss::ExecPattern
================
*/
void ccBoss::ExecPattern( int pat, int p0, int p1, int p2 )
{
    int patTbl[5] = { pat, p0, p1, p2, -1 };

    ExecPatternIndex( patTbl, 0 );
}

/*
================
ccBoss::ChangeNextPattern
================
*/
void ccBoss::ChangeNextPattern()
{
    int action;
    int *tbl;

    tbl = patTbl;
    action = tbl[patIndex];
    if ( action == -1 )
    {
        patIndex = 0;
    }
    moveSpd = 0;
    ccVu0ClearVector( moveVector );
    if ( !CheckEpitaph() )
    {
        ChangeAction( 0, 1, 4 );
    }
    else
    {
        ChangeAction( 12, 3, 4 );
    }
    patIndex = ExecPatternIndex( tbl, patIndex );
}

/*
================
ccBoss::ChangeAction
================
*/
void ccBoss::ChangeAction( short n, short forbid, int af )
{
    int chg;

    chg = 0;
    switch ( forbid )
    {
    case 0:
        if ( !actForbid )
        {
            chg = 1;
        }
        break;
    case 1:
        actForbid = 0;
        chg = 1;
        break;
    case 2:
        actForbid = forbid;
        chg = 1;
        break;
    case 3:
        actForbid = forbid;
        chg = 1;
        break;
    }
    if ( chg )
    {
        actNum = n;
        actProccess = 0;
        actCount = 0;
        if ( af )
        {
            if ( actAnmTbl[actNum] )
            {
                anm->SetAnm( (ccAnmChunk *)ccsc->GetChunk( actAnmTbl[actNum] ), 0 );
                if ( !epitaph )
                {
                    if ( actNum == 12 )
                    {
                        epitaph = 1;
                    }
                }
            }
        }
    }
}

/*
================
ccBoss::PreDrawAnm
================
*/
void ccBoss::PreDrawAnm()
{
    anmStatus = anm->AnimateForward();
    anm->SetMatrix_PosRotZYX( pos, dirc );
}

/*
================
ccBoss::Draw
================
*/
#ifdef NON_MATCHING // 0045d4b0 Draw__6ccBossFv OPEN: 312 of 318 words, size/frame: retail loads ccDrawEnv::active into s1 before the fptosi call that computes the shadow alpha (frame 96, one more saved register) and the stack slots of near and the ambient vectors follow; compiled reloads active after the call; control flow, constants and calls otherwise agree
void ccBoss::Draw()
{
    float ambs[4];
    float amb[4];
    int near;

    worldman->SetActiveLayer( 5 );
    if ( condition.dead != 0 )
    {
        if ( condition.dead == 4 )
        {
            ccDrawEnv::active->SetFogBlend( 60.0f, 0xc0c060 );
        }
        else if ( condition.dead == 5 )
        {
            if ( affectColorFix == 0 )
            {
                affectColorRate = 0;
                affectColor = 0;
            }
        }
        else if ( condition.dead != 5 )
        {
            if ( condition.dead != 1 || m_bEraseTarget == 0 )
            {
                ccDrawEnv::active->SetFogBlend( 60.0f, 0 );
            }
        }
    }
    else
    {
        if ( affectColorFix )
        {
            ccDrawEnv::active->SetFogBlend( affectColorRate, affectColor );
        }
        else if ( affectColorRate )
        {
            affectColorRate = affectColorRate + affectColorCnt;
            if ( affectColorRate <= 0 )
            {
                affectColorRate = 0;
                affectColor = 0;
            }
            ccDrawEnv::active->SetFogBlend( affectColorRate, affectColor );
        }
        else
        {
            conditionColor = 0;
            if ( conditionNum != -1 && eventMng->status == 0 )
            {
                switch ( conditionNum )
                {
                case 0:
                    conditionColor = 0x7000e0;
                    break;
                case 1:
                    conditionColor = 0xe0e0;
                    break;
                case 3:
                    conditionColor = 0xb070e0;
                    break;
                case 4:
                    conditionColor = 0xe0;
                    break;
                case 5:
                    conditionColor = 0xe0e0;
                    break;
                case 6:
                    conditionColor = 0x100010;
                    break;
                }
            }
            if ( conditionColor )
            {
                conditionColorRate = conditionColorRate + conditionColorCnt;
                if ( conditionColorRate >= 60 )
                {
                    conditionColorRate = 60;
                    conditionColorCnt = -2;
                }
                else if ( conditionColorRate <= 0 )
                {
                    conditionColorRate = 0;
                    conditionColorCnt = 12;
                }
                ccDrawEnv::active->SetFogBlend( conditionColorRate, conditionColor );
            }
        }
    }
    near = 0;
    if ( transDist && checkCameraType() != 1 )
    {
        if ( game->area == 0 )
        {
            transparency = setTransparency * ccGetCameraTransparency( pos, base->width, base->height, 4000.0f, 400.0f, near );
        }
        else
        {
            transparency = setTransparency * ccGetCameraTransparency( pos, base->width, base->height, 7000.0f, 600.0f, near );
        }
        if ( near )
        {
            ccDrawEnv::active->shadowAlpha = ( (int)( 256.0f * setTransparency ) + 1 ) >> 1;
        }
        else
        {
            ccDrawEnv::active->shadowAlpha = ( (int)( 256.0f * transparency ) + 1 ) >> 1;
        }
    }
    else
    {
        transparency = setTransparency;
        ccDrawEnv::active->shadowAlpha = ( (int)( 256.0f * setTransparency ) + 1 ) >> 1;
    }
    anm->localtp = transparency;
    if ( !( transparency < 0.05f ) || near )
    {
        ccDrawEnv::active->shadowLength = base->height + 2.0f * base->height;
        if ( hitAttribute & 0x40000 )
        {
            ccDrawEnv::active->GetAmbient( amb );
            ambs[0] = amb[0];
            ambs[1] = amb[1];
            ambs[2] = amb[2];
            ccDrawEnv::active->SetAmbient( ambs );
            worldman->SleepDistantLight();
            anm->Draw();
            worldman->AwakeDistantLight();
            ccDrawEnv::active->SetAmbient( amb );
        }
        else
        {
            anm->Draw();
        }
    }
    ccDrawEnv::active->shadowAlpha = 128;
    ccDrawEnv::active->ResetFogBlend();
    worldman->SetActiveLayer( 0 );
}
#endif

/*
================
ccBoss::DrawParts
================
*/
void ccBoss::DrawParts( ccAnm *pa, int cf )
{
    worldman->SetActiveLayer( 1 );
    if ( cf )
    {
        if ( affectColor )
        {
            ccDrawEnv::active->SetFogBlend( affectColorRate, affectColor );
        }
        else if ( conditionColor )
        {
            ccDrawEnv::active->SetFogBlend( conditionColorRate, conditionColor );
        }
    }
    pa->Draw();
    ccDrawEnv::active->ResetFogBlend();
    worldman->SetActiveLayer( 0 );
}

/*
================
ccBoss::DrawPartsClump
================
*/
void ccBoss::DrawPartsClump( ccClump *pa )
{
    worldman->SetActiveLayer( 1 );
    pa->Draw();
    worldman->SetActiveLayer( 0 );
}

/*
================
ccBoss::SpdUp
================
*/
void ccBoss::SpdUp( float ms, float rate )
{
    if ( moveSpd < ms )
    {
        moveSpd += rate;
        if ( !( moveSpd < ms ) )
        {
            moveSpd = ms;
        }
    }
}

/*
================
ccBoss::SpdDown
================
*/
void ccBoss::SpdDown( float ms, float rate )
{
    if ( moveSpd > ms )
    {
        moveSpd -= rate;
        if ( moveSpd <= ms )
        {
            moveSpd = ms;
        }
    }
}

/*
================
ccBoss::InitAfterImage
================
*/
void ccBoss::InitAfterImage( ccAnm *, int  )
{
    ReleaseAfterImage();
    m_aiMngr.maxAfterImgs = 0;
    m_aiMngr.bInitialized = 0;
    m_aiMngr.maxAfterImgs = 256;
    m_aiMngr.bInitialized = 1;
    m_aiMngr.m_shadowLength = base->height + 2.0f * base->height;
    ccVu0ClearVector( m_aiMngr.m_shadowVector );
    m_aiMngr.m_setPreDrawCB = 0;
    m_bUseAfterImage = 1;
    drawAfterImageSW = 1;
    SetBlendTypeAfterImage( 1 );
}

/*
================
ccBoss::ReleaseAfterImage
================
*/
void ccBoss::ReleaseAfterImage()
{
    if ( m_bUseAfterImage )
    {
        m_aiMngr.Release();
        m_bUseAfterImage = 0;
        drawAfterImageSW = 0;
    }
}

/*
================
ccBoss::EntryAfterImage
================
*/
ccBossAfterImageEx *ccBoss::EntryAfterImage( ENTRYAFTERIMAGE_T *eai )
{
    if ( m_bUseAfterImage == 1 )
    {
        return m_aiMngr.EntryAfterImageAnm( anm, eai, pos, dirc );
    }
    return 0;
}

/*
================
ccBoss::DrawAfterImages
================
*/
void ccBoss::DrawAfterImages()
{
    if ( m_bUseAfterImage && drawAfterImageSW )
    {
        worldman->SetActiveLayer( 3 );
        m_aiMngr.DrawAll();
        worldman->SetActiveLayer( 0 );
    }
}

/*
================
ccBoss::SetBlendTypeAfterImage
================
*/
void ccBoss::SetBlendTypeAfterImage( unsigned char t )
{
    m_aiMngr.blendType = t;
}

/*
================
ccBoss::EntryAfterImageAnm
================
*/
ccBossAfterImageEx *ccBoss::EntryAfterImageAnm( ccAnm *a, float *p, float *d, ENTRYAFTERIMAGE_T *eai )
{
    if ( m_bUseAfterImage == 1 )
    {
        return m_aiMngr.EntryAfterImageAnm( a, eai, p, d );
    }
    return 0;
}

/*
================
ccBoss::IsValidArea
================
*/
#ifdef NON_MATCHING // 0045de40 IsValidArea__6ccBossFPf OPEN: 53 of 62 words, register/schedule: retail loads the 3000.0f and 500.0f constants before centerPos[0]; the compiled body loads centerPos[0] first and so is one word longer, shifting the rest
int ccBoss::IsValidArea( float *_posP )
{
    float mx;
    float my;
    float x;
    float y;
    float _pos[4];

    ccTransPosP2W( _pos, _posP );
    mx = 3000.0f + centerPos[0] - 500.0f;
    my = 3000.0f + centerPos[1] - 500.0f;
    x = fabs( _pos[0] );
    y = fabs( _pos[1] );
    if ( x < mx )
    {
        if ( y < my )
        {
            return 1;
        }
    }
    return 0;
}
#endif

/*
================
ccBoss::EraseCmndTarget
================
*/
void ccBoss::EraseCmndTarget()
{
    if ( condition.dead == 0 )
    {
        if ( ccCheckTarget( this ) )
        {
            condition.dead = 1;
            m_bBodyHitOnErase = bodyHitSW;
            OffBodyHit();
            m_bEraseTarget = 1;
        }
    }
}

/*
================
ccBoss::EntryCmndTarget
================
*/
void ccBoss::EntryCmndTarget()
{
    if ( !CheckExit() )
    {
        if ( ccCheckTarget( this ) )
        {
            condition.dead = 0;
            if ( m_bBodyHitOnErase )
            {
                OnBodyHit();
                m_bBodyHitOnErase = 0;
            }
            m_bEraseTarget = 0;
        }
    }
}

/*
================
ccBoss::SelectTarget
================
*/
#ifdef NON_MATCHING // 0045e070 SelectTarget__6ccBossFif OPEN: 349 of 432 words, register/schedule: retail keeps pcnum in v0 (count loop on v1) and the selection state in a2/a3/a0/v1/t1 with the per-case temporaries in t0/t2/t3; compiled allocates them differently (frame 112 against 128: retail also reserves the second tposP); control flow, case table and calls agree
ccChar *ccBoss::SelectTarget( int targetType, float radius )
{
    float p[4];
    ccChar *ret;
    short sn;
    int i;
    ccBattleAbility *tba;
    short maxV;
    short minV;
    ccChar *maxChar;
    ccChar *minChar;
    ccChar *tt;
    ccChar *pc;
    ccCondition *tcon;
    int pcnum;
    float tposP[4];

    tt = cmndPcRoot;
    pcnum = 0;
    while ( tt )
    {
        pcnum++;
        tt = tt->cmndLink;
    }
    if ( pcnum == 1 && cmndPcRoot->condition.dead != 0 )
    {
        targetDirc = dirc[2];
        moveDirc = dirc[2];
        return 0;
    }
    if ( targetType == 0 )
    {
        return ccSearchNearPerson( this, 3, 0, radius );
    }
    if ( targetType == 1 )
    {
        ccChar *ret;
        ccChar *pc;
        float tposP[4];
        float dist1;
        float dist0;

        ret = 0;
        dist0 = 1.17549435e-38f;
        for ( pc = cmndPcRoot; pc; pc = pc->cmndLink )
        {
            if ( pc->condition.dead == 0 )
            {
                sceVu0CopyVector( tposP, pc->posP );
                dist1 = ccGetDist( posP, tposP );
                if ( dist0 < dist1 )
                {
                    dist0 = dist1;
                    ret = pc;
                }
            }
        }
        return ret;
    }
    minV = 32767;
    maxV = -32768;
    maxChar = 0;
    minChar = 0;
    pc = cmndPcRoot;
    for ( i = 0; i < pcnum; i++, pc = pc->cmndLink )
    {
        if ( pc->HP <= 0 )
        {
            continue;
        }
        tba = &( (ccSpcParam *)pc->personality )->real.battleAbility;
        tcon = &pc->condition;
        switch ( targetType )
        {
        case 2:
            if ( maxV < pc->HP )
            {
                maxV = pc->HP;
                maxChar = pc;
            }
            break;
        case 3:
            if ( minV > pc->HP )
            {
                minV = pc->HP;
                minChar = pc;
            }
            break;
        case 4:
            if ( maxV < tba->pAtk )
            {
                maxV = tba->pAtk;
                maxChar = pc;
            }
            break;
        case 5:
            if ( minV > tba->pAtk )
            {
                minV = tba->pAtk;
                minChar = pc;
            }
            break;
        case 6:
            if ( maxV < tba->pDef )
            {
                maxV = tba->pDef;
                maxChar = pc;
            }
            break;
        case 7:
            if ( minV > tba->pDef )
            {
                minV = tba->pDef;
                minChar = pc;
            }
            break;
        case 8:
            if ( maxV < tba->mAtk )
            {
                maxV = tba->mAtk;
                maxChar = pc;
            }
            break;
        case 9:
            if ( minV > tba->mAtk )
            {
                minV = tba->mAtk;
                minChar = pc;
            }
            break;
        case 10:
            if ( maxV < tba->mDef )
            {
                maxV = tba->mDef;
                maxChar = pc;
            }
            break;
        case 11:
            if ( minV > tba->mDef )
            {
                minV = tba->mDef;
                minChar = pc;
            }
            break;
        case 12:
            if ( tcon->curse == 0 && tcon->sleep == 0 && tcon->confusion == 0 && tcon->charm == 0
                && tcon->poison == 0 && tcon->paralysis == 0
                && ( tcon->speed == 0 || tcon->speedValue >= 1.0f ) )
            {
                minChar = pc;
            }
            break;
        case 13:
            sn = 0;
            if ( tcon->curse )
            {
                sn++;
            }
            if ( tcon->sleep )
            {
                sn++;
            }
            if ( tcon->confusion )
            {
                sn++;
            }
            if ( tcon->charm )
            {
                sn++;
            }
            if ( tcon->poison )
            {
                sn++;
            }
            if ( tcon->paralysis )
            {
                sn++;
            }
            if ( tcon->speed && tcon->speedValue < 1.0f )
            {
                sn++;
            }
            if ( maxV < sn )
            {
                maxV = sn;
                maxChar = pc;
            }
            break;
        case 14:
            sn = 0;
            if ( tcon->curse )
            {
                sn++;
            }
            if ( tcon->sleep )
            {
                sn++;
            }
            if ( tcon->confusion )
            {
                sn++;
            }
            if ( tcon->charm )
            {
                sn++;
            }
            if ( tcon->poison )
            {
                sn++;
            }
            if ( tcon->paralysis )
            {
                sn++;
            }
            if ( tcon->speed && tcon->speedValue < 1.0f )
            {
                sn++;
            }
            if ( minV < sn )
            {
                minV = sn;
                minChar = pc;
            }
            break;
        }
    }
    ret = 0;
    if ( minChar )
    {
        ret = minChar;
    }
    else if ( maxChar )
    {
        ret = maxChar;
    }
    if ( ret && radius != 0.0f )
    {
        sceVu0CopyVector( tposP, ret->posP );
        ccTransPosW2P( p, pos );
        if ( !( ccGetDist( p, tposP ) <= radius ) )
        {
            ret = 0;
        }
    }
    return ret;
}
#endif

/*
================
ccBoss::InitBossEffect
================
*/
void ccBoss::InitBossEffect( int  )
{
}

/*
================
ccBoss::DrawBossEffect
================
*/
void ccBoss::DrawBossEffect()
{
}

/*
================
ccBoss::InitBossCamera
================
*/
void ccBoss::InitBossCamera( float height, float depth )
{
    float v[4];

    ccVu0ClearVector( v );
    v[2] = height;
    v[1] = depth;
    if ( bossCam )
    {
        delete bossCam;
    }
    bossCam = new ccBossCam( v, &pos );
    bossCamSW = 1;
    if ( bossCam )
    {
        changeCamera( 2 );
    }
    ccIBossEff::cmn_bossCam = bossCam;
}

/*
================
ccBoss::InitCenterPos
================
*/
void ccBoss::InitCenterPos()
{
    ccDummyPosChunk *dmy;

    dmy = (ccDummyPosChunk *)worldman->eventmap->ccs->GetChunk( "DMY_center01" );
    sceVu0CopyVector( centerPos, dmy->pos );
    centerPos[3] = 1.0f;
    ccTransPosW2P( centerPosP, centerPos );
}

/*
================
ccBoss::LockPlayer
================
*/
void ccBoss::LockPlayer( int chatExcept )
{
    menuForbid = ccMenu->forbid;
    lockPlayer = 1;
    bReserveForbidMenu = 1;
    bReserveForbidChatExcept = chatExcept;
}

/*
================
ccBoss::UnlockPlayer
================
*/
void ccBoss::UnlockPlayer()
{
    lockPlayer = 0;
    bReserveForbidMenu = -1;
}

/*
================
ccBoss::BeginStageEffect
================
*/
int ccBoss::BeginStageEffect( int rgba, int t0, int t1, int t2 )
{
    if ( useStageEff )
    {
        bStageEffFlag = 1;
        return scStageFade->EntryFlash3( t0, t1, t2, rgba, 0.0f, 0.0f, 512.0f, 384.0f );
    }
    return -1;
}

/*
================
ccBoss::CheckStageEffect
================
*/
int ccBoss::CheckStageEffect( int id )
{
    if ( id < 0 || id >= 4 )
    {
        return 0;
    }
    return scStageFade->CheckFade( id );
}

/*
================
ccBoss::EndStageEffect
================
*/
void ccBoss::EndStageEffect( int &id, int rgba, int t )
{
    if ( useStageEff )
    {
        if ( CheckStageEffect( id ) )
        {
            scStageFade->DeleteFade( id );
            if ( t > 0 )
            {
                bStageEffFlag = 0;
                scStageFade->EntryFlash( t, rgba, 0.0f, 0.0f, 512.0f, 384.0f );
            }
            id = -1;
        }
    }
}

/*
================
ccBoss::InitStageEffect
================
*/
#ifdef NON_MATCHING // 0045eac0 InitStageEffect__6ccBossFv OPEN: 74 of 87 words, control flow: retail's inline new ccLayer also clears the sort list (sw zero,40) before the packet-controller-only constructor path's store; ccLayer's default constructor leaves it uninitialised
void ccBoss::InitStageEffect()
{
    stageLayer = new ccLayer;
    scStageFade = new ccScFade;
    stageLayer->Init( 2, sysLayer.view );
    stageLayer->view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    scStageFade->Init();
    scStageFade->layer = stageLayer;
    useStageEff = 1;
    bStageEffFlag = 0;
    stageSW = 1;
}
#endif

/*
================
ccBoss::DrawStageEffect
================
*/
void ccBoss::DrawStageEffect()
{
    if ( useStageEff )
    {
        scStageFade->SendPacket();
    }
}

/*
================
ccBoss::CalcTargetInfo
================
*/
void ccBoss::CalcTargetInfo()
{
    if ( ccCheckTarget( targetChar ) )
    {
        sceVu0CopyVector( targetPosP, targetChar->posP );
        sceVu0CopyVector( targetPos, targetChar->pos );
        targetDirc = ccGetDirc( posP, targetPosP );
        targetDist = ccGetDist( posP, targetPosP );
    }
}

/*
================
ccBoss::CalcEffectCameraPos
================
*/
void ccBoss::CalcEffectCameraPos( float *tpos, float d, float *p )
{
    float tposP[4];
    float mat[4][4];
    float offset[4];
    float tdirc;

    ccTransPosW2P( tposP, tpos );
    tdirc = ccGetDirc( tposP, centerPosP );
    ccVu0ClearVector( offset );
    offset[0] = d;
    sceVu0UnitMatrix( mat );
    sceVu0RotMatrixZ( mat, mat, -1.5707964f );
    sceVu0RotMatrixZ( mat, mat, tdirc );
    sceVu0ApplyMatrix( offset, mat, offset );
    sceVu0AddVector( p, tposP, offset );
    ccTransPosP2W( p, p );
}

/*
================
ccBoss::OffBossCamera
================
*/
void ccBoss::OffBossCamera()
{
    float cp[4];
    float cv[4];
    float cr[4];

    if ( bossCamSW )
    {
        if ( bossCam )
        {
            cameraGetPos( cp, 2 );
            cameraGetView( cv, 2 );
            cameraGetRot( cr, 2 );
            cameraSetPos( cp, 1 );
            cameraSetView( cv, 1 );
            cameraSetRot( cr, 1 );
        }
        changeCamera( 1 );
    }
    bossCamSW = 0;
}

/*
================
ccBoss::BeginDeadEffect
================
*/
#ifdef NON_MATCHING // 0045ee90 BeginDeadEffect__6ccBossFff OPEN: 2 of 126 words, register/schedule: the boss-id range test's second slti lands in v0 where retail uses at
ccIBossEff *ccBoss::BeginDeadEffect( float dist, float height )
{
    short bossID;
    float offset[4];
    float cp[4];
    float mat[4][4];

    ccVu0ClearVector( offset );
    sceVu0UnitMatrix( mat );
    offset[0] = dist;
    offset[2] = height;
    sceVu0RotMatrixZ( mat, mat, dirc[2] );
    sceVu0RotMatrixZ( mat, mat, -1.5707964f );
    sceVu0ApplyMatrix( offset, mat, offset );
    sceVu0AddVector( cp, posP, offset );
    ccTransPosP2W( cp, cp );
    OffBossCamera();
    changeCamera( 3 );
    cameraSetPos( cp, 3 );
    cameraSetView( pos, camID );
    LockPlayer( 0 );
    bossID = base->id;
    if ( bossID < 7 || bossID >= 10 )
    {
        ccSqFade( 0, 0, 30, 3 );
    }
    return ccGetBossEffAdrs( ccBossEffDeadCreate( pos, pos, 0 ) );
}
#endif

/*
================
bossAffectFunc
================
*/
static void bossAffectFunc( ccChar *ch )
{
    ccBoss *bs;

    bs = (ccBoss *)ch;
    bs->Affect();
}

/*
================
ccGetBossSkillParam
================
*/
ccSkillParam *ccGetBossSkillParam( int skillID )
{
    return &BossSkillTbl[skillID];
}

/*
================
_ccBossSkillDamage
================
*/
static int _ccBossSkillDamage( ccBoss *attacker, ccChar *target, ccSkillParam *skillParam );

#ifdef NON_MATCHING // 0045f0e0 _ccBossSkillDamage__FP6ccBossP6ccCharP12ccSkillParam OPEN: 13 of 228 words, register/schedule: the halved damage converts to float before the 0.5f constant loads in retail; compiled loads the constant first
static int _ccBossSkillDamage( ccBoss *attacker, ccChar *target, ccSkillParam *skillParam )
{
    struct S
    {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    int result;
    int i;
    short damage;
    float range;
    int halfDmgFlag;
    S *s;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    result = 0;
    if ( !ccCheckTarget( attacker ) || attacker->condition.dead != 0 )
    {
        ccSys->spadAdrs = (unsigned int)s;
        return 0;
    }
    halfDmgFlag = skillParam->type & 0x8000;
    range = skillParam->targetRange;
    if ( range >= 0.0f )
    {
        if ( !ccCheckTarget( target ) || target->condition.dead != 0 )
        {
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
    }
    if ( range > 0.0f )
    {
        sceVu0CopyVector( s->pos0, target->posP );
        for ( i = 0; i < 3; i++ )
        {
            ccChar *cmnd = ccPartyManager.memberChar[i];

            if ( ccCheckTarget( cmnd ) && cmnd->condition.dead == 0 )
            {
                sceVu0CopyVector( s->pos1, cmnd->posP );
                sceVu0SubVector( s->pos1, s->pos1, s->pos0 );
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) ) - cmnd->GetBaseParam()->width;
                if ( s->dist <= range )
                {
                    damage = attacker->CalcBattleDamage( cmnd, skillParam, 1.0f, -1 );
                    if ( halfDmgFlag && target != cmnd )
                    {
                        damage = damage * 0.5f;
                    }
                    cmnd->EntryAffect( attacker, 1, damage, 0, 0 );
                    result++;
                }
            }
        }
    }
    else if ( range < 0.0f )
    {
        for ( i = 0; i < 3; i++ )
        {
            ccChar *cmnd = ccPartyManager.memberChar[i];

            if ( ccCheckTarget( cmnd ) && cmnd->condition.dead == 0 )
            {
                damage = attacker->CalcBattleDamage( cmnd, skillParam, 1.0f, -1 );
                cmnd->EntryAffect( attacker, 1, damage, 0, 0 );
                result++;
            }
        }
    }
    else
    {
        damage = attacker->CalcBattleDamage( target, skillParam, 1.0f, -1 );
        target->EntryAffect( attacker, 1, damage, 0, 0 );
        result = 1;
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}
#endif

/*
================
_ccBossSkillDamage
================
*/
static int _ccBossSkillDamage( ccBoss *attacker, float *tPos, ccSkillParam *skillParam );

#ifdef NON_MATCHING // 0045f470 _ccBossSkillDamage__FP6ccBossPfP12ccSkillParam OPEN: 14 of 194 words, register/schedule: the halved damage converts to float before the 0.5f constant loads in retail; compiled loads the constant first
static int _ccBossSkillDamage( ccBoss *attacker, float *tPos, ccSkillParam *skillParam )
{
    struct S
    {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    int result;
    int i;
    short damage;
    float range;
    int halfDmgFlag;
    S *s;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    result = 0;
    if ( !ccCheckTarget( attacker ) )
    {
        ccSys->spadAdrs = (unsigned int)s;
        return 0;
    }
    halfDmgFlag = skillParam->type & 0x8000;
    range = skillParam->targetRange;
    if ( skillParam->type & 0x2000 )
    {
        sceVu0CopyVector( s->pos0, attacker->posP );
    }
    else
    {
        ccTransPosW2P( s->pos0, tPos );
    }
    if ( range > 0.0f )
    {
        for ( i = 0; i < 3; i++ )
        {
            ccChar *cmnd = ccPartyManager.memberChar[i];

            if ( ccCheckTarget( cmnd ) && cmnd->condition.dead == 0 )
            {
                sceVu0CopyVector( s->pos1, cmnd->posP );
                sceVu0SubVector( s->pos1, s->pos1, s->pos0 );
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) ) - cmnd->GetBaseParam()->width;
                if ( s->dist <= range )
                {
                    damage = attacker->CalcBattleDamage( cmnd, skillParam, 1.0f, -1 );
                    if ( halfDmgFlag )
                    {
                        damage = damage * 0.5f;
                    }
                    cmnd->EntryAffect( attacker, 1, damage, 0, 0 );
                    result++;
                }
            }
        }
    }
    else if ( range < 0.0f )
    {
        for ( i = 0; i < 3; i++ )
        {
            ccChar *cmnd = ccPartyManager.memberChar[i];

            if ( ccCheckTarget( cmnd ) && cmnd->condition.dead == 0 )
            {
                damage = attacker->CalcBattleDamage( cmnd, skillParam, 1.0f, -1 );
                cmnd->EntryAffect( attacker, 1, damage, 0, 0 );
                result++;
            }
        }
    }
    else
    {
        result = 0;
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}
#endif

/*
================
ccBossSkillDamage
================
*/
int ccBossSkillDamage( ccBoss *attacker, float *tPos, ccSkillParam *skillParam )
{
    int result;
    int bEraseCmnd;

    bEraseCmnd = attacker->m_bEraseTarget;
    attacker->EntryCmndTarget();
    result = _ccBossSkillDamage( attacker, tPos, skillParam );
    if ( bEraseCmnd )
    {
        attacker->EraseCmndTarget();
    }
    return result;
}

#ifdef NON_MATCHING // 0045f8b0 ccBossSkillDamage__FP6ccBossP6ccChari OPEN: 65 of 79 words, call set: register/schedule: needs ccBossSkillDamage, EntryCmndTarget and EraseCmndTarget expanded three levels deep; the unit's -inline auto stops at the second, leaving calls to EntryCmndTarget/EraseCmndTarget/ccCheckTarget (flags.tsv would need level=4)
// invented name: the Entry/EraseCmndTarget wrapper around the ccChar target version, expanded
// into ccBossSkillDamage( ccBoss *, ccChar *, int ) (retail has no out-of-line copy)
static int ccBossSkillDamage( ccBoss *attacker, ccChar *target, ccSkillParam *skillParam )
{
    int result;
    int bEraseCmnd;

    bEraseCmnd = attacker->m_bEraseTarget;
    attacker->EntryCmndTarget();
    result = _ccBossSkillDamage( attacker, target, skillParam );
    if ( bEraseCmnd )
    {
        attacker->EraseCmndTarget();
    }
    return result;
}

/*
================
ccBossSkillDamage
================
*/
/*
================
ccBossSkillDamage
================
*/
int ccBossSkillDamage( ccBoss *attacker, ccChar *target, int skillID )
{
    return ccBossSkillDamage( attacker, target, ccGetBossSkillParam( skillID ) );
}
#endif

/*
================
ccBossSkillDamage
================
*/
#ifdef NON_MATCHING // 0045f9f0 ccBossSkillDamage__FP6ccBossPfi OPEN: 65 of 79 words, call set: register/schedule: needs ccBossSkillDamage, EntryCmndTarget and EraseCmndTarget expanded three levels deep; the unit's -inline auto stops at the second, leaving calls to EntryCmndTarget/EraseCmndTarget/ccCheckTarget (flags.tsv would need level=4)
int ccBossSkillDamage( ccBoss *attacker, float *tPos, int skillID )
{
    return ccBossSkillDamage( attacker, tPos, ccGetBossSkillParam( skillID ) );
}
#endif



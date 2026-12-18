// skill.cpp -- the skill system: its request and check helpers, and the ccSkill systems (Main, FallSystem, TornadoSystem and the rest)

#include "source/skill.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "source/common.h"
#include "system/thread.h"
#include "source/particle.h"
#include "source/camera.h"
#include "system/font.h"
#include "source/effect.h"
#include "source/sndlib.h"
#include "source/player.h"
#include "source/spc.h"
#include "source/personal.h"
#include "source/boss.h"
#include "source/party.h"
#include "source/gamectrl.h"
#include "source/calc.h"
#include "source/world_man.h"
#include "system/libccs.h"
#include "system/libccs2.h"
#include "system/system.h"
#include "source/effect2.h"
#include "source/menu.h"
#include "source/menuwin.h"
#include "source/entctrl.h"
#include "source/boss02.h"

/*
================
ccThSkill
================
*/
void ccThSkill( void *data )
{
    ccTscb *tsm;
    ccSkill *sp;
    ccSkill *np;

    tsm = (ccTscb *)data;
    tsm->name = "SKILL";
    tsm->func = ccThSkillDelete;
    tsm->tmng = 0;
    SkillEntryTop = 0;
    SkillEntryTail = 0;
    SkillEntryNum = 0;
    xnote_ccs = ccStream::GetCCSAdrs( "xnote" );
    while ( 1 )
    {
        tsm->Breath( 1 );
        for ( sp = SkillEntryTop; sp; sp = np )
        {
            np = sp->next;
            if ( sp->Main() )
            {
                delete sp;
            }
        }
    }
}

/*
================
ccThSkillDelete
================
*/
void ccThSkillDelete( void * )
{
    ccSkill *np;
    ccSkill *sp;

    for ( sp = SkillEntryTop; sp; sp = np )
    {
        np = sp->next;
        delete sp;
    }
}

/*
================
ccSkillCheck
================
*/
#ifdef NON_MATCHING // 005723e0 ccSkillCheck__FP6ccChar OPEN: 33 of 78 words, control flow: retail shares one return block across the actNum 17/18 tests (compiled: ternary value)
int ccSkillCheck( ccChar *cp )
{
    ccSkill *sp;
    ccSkill *np;

    for ( sp = SkillEntryTop; sp; sp = np )
    {
        np = sp->next;
        if ( sp->creator == cp && sp->ID != 0 && sp->endFlag == 0 && ( cp->base->type & 0x0700000f ) )
        {
            if ( sp->unwired == 1 || ( ccGetSkillParam( sp->ID )->type & 1 ) ||
                 ( ( ccGetSkillParam( sp->ID )->type & 2 ) ? plw.pw->actNum == 17 : plw.pw->actNum == 18 ) )
            {
                return sp->ID;
            }
        }
    }
    return 0;
}
#endif

/*
================
ccSkillCostCheck
================
*/
int ccSkillCostCheck( ccChar *cp, int id )
{
    return ccSkillCostCheck( cp, ccGetSkillParam( id ) );
}

/*
================
ccSkillCostCheck
================
*/
int ccSkillCostCheck( ccChar *cp, ccSkillParam *param )
{
    return cp->SP >= param->cost;
}

/*
================
ccSkillAttributeCheck
================
*/
int ccSkillAttributeCheck( int id )
{
    return ccSkillAttributeCheck( ccGetSkillParam( id ) );
}

/*
================
ccSkillAttributeCheck
================
*/
int ccSkillAttributeCheck( ccSkillParam *param )
{
    int result;

    result = -1;
    if ( param->type & 4 )
        result = 2;
    if ( param->type & 8 )
        result = 3;
    if ( param->type & 0x10 )
        result = 4;
    if ( param->type & 0x20 )
        result = 5;
    if ( param->type & 0x40 )
        result = 6;
    if ( param->type & 0x80 )
        result = 7;
    return result;
}

/*
================
ccSkillCostConsume
================
*/
int ccSkillCostConsume( ccChar *cp, ccSkillParam *param )
{
    if ( cp->SP < param->cost )
        return 0;
    cp->SP -= param->cost;
    return 1;
}

/*
================
ccSkillRangeCheck
================
*/
int ccSkillRangeCheck( int id, float dist )
{
    return ccSkillRangeCheck( ccGetSkillParam( id ), dist );
}

/*
================
ccSkillRangeCheck
================
*/
int ccSkillRangeCheck( ccSkillParam *param, float dist )
{
    if ( dist <= param->triggerRange )
        return 1;
    return 0;
}

/*
================
ccSkillRecoveryCheck
================
*/
int ccSkillRecoveryCheck( int sid )
{
    switch ( sid )
    {
    case 156:
    case 157:
    case 158:
    case 163:
    case 164:
    case 165:
    case 169:
    case 170:
    case 171:
    case 172:
    case 173:
    case 174:
        return 178;
    case 159:
    case 160:
    case 161:
    case 162:
    case 166:
    case 167:
    case 168:
        return 179;
    default:
        return 179;
    }
}

/*
================
ccSkillRequest
================
*/
void ccSkillRequest( ccChar *cp, ccChar *tp, int id )
{
    _ccSkillRequest( cp, tp, id, 0 );
}

/*
================
ccItemSkillCompel
================
*/
void ccItemSkillCompel( ccChar *cp, ccChar *tp, int id, int anm )
{
    ccSkill *sp;

    if ( id != -1 )
    {
        sp = _ccSkillRequest( cp, tp, id, anm ? 2 : 1 );
        if ( sp )
        {
            sp->successFlag = 1;
        }
    }
}

/*
================
ccItemSkillRequest
================
*/
void ccItemSkillRequest( ccChar *cp, ccChar *tp, int id, int anm )
{
    if ( id != -1 )
    {
        _ccSkillRequest( cp, tp, id, anm ? 2 : 1 );
    }
}

/*
================
ccItemSkillRequestParam
================
*/
void ccItemSkillRequestParam( ccChar *cp, ccChar *tp, int id, int param, int anm )
{
    ccSkill *sp;

    if ( id != -1 )
    {
        sp = _ccSkillRequest( cp, tp, id, anm ? 2 : 1 );
        if ( sp )
        {
            sp->cParam = param;
        }
    }
}

/*
================
ccSkillRequestParam
================
*/
void ccSkillRequestParam( ccChar *cp, ccChar *tp, int id, int param )
{
    ccSkill *sp;

    sp = _ccSkillRequest( cp, tp, id, 0 );
    if ( sp )
    {
        sp->cParam = param;
    }
}

/*
================
_ccSkillRequest
================
*/
ccSkill *_ccSkillRequest( ccChar *cp, ccChar *tp, int id, int type )
{
    ccBattleAbility *tbtElm;
    ccBattleAbility *tbt;
    int adef;
    int atr;
    char name[20];
    int sf;
    ccSkill *np;
    ccSkill *sp;

    if ( type == 0 || type == 2 )
    {
        for ( sp = SkillEntryTop; sp; sp = np )
        {
            np = sp->next;
            if ( sp->creator == cp && sp->ID == 1 )
            {
                cp->skillStatus = 0;
                sp->endFlag = 1;
            }
        }
        if ( type == 0 && id > 1 && !( ccGetSkillParam( id )->type & 0x50000 ) && id != 178 && id != 179 && id != 180 )
        {
            cp->SP = cp->GetSP() - ccGetSkillParam( id )->cost;
        }
    }
    sp = 0;
    if ( id )
    {
        sp = new ccSkill( id );
        sp->type = type;
        sp->creator = cp;
        sp->target = tp;
        sp->param = ccGetSkillParam( id );
        sceVu0CopyVector( sp->cPos, cp->pos );
        sceVu0CopyVector( sp->cDirc, cp->dirc );
        sp->cHeight = cp->base->height;
        if ( ccCheckTarget( tp ) )
        {
            sceVu0CopyVector( sp->tPos, tp->pos );
            sp->tType = tp->base->type;
            if ( cp != tp && id != 1 && !( ccGetSkillParam( id )->type & 0x30000 ) && id != 178 && id != 179 && id != 180 &&
                 ( type == 0 || type == 2 ) )
            {
                effSkillStart( tp, id, type == 2 ? 1 : 0, 1 );
            }
        }
        sp->skillType = ccGetSkillParam( id )->type;
        if ( ( sp->skillType & 0x30000 ) && id != 178 && id != 179 && id != 180 )
        {
            sp->conFlag = 1;
        }
        if ( type == 1 )
        {
            effSkillStart( cp, id, 1, 0 );
        }
        else
        {
            sf = 1;
            if ( type == 2 )
            {
                sf = 9;
            }
            cp->skillID = id;
            cp->skillStatus = sf;
            cp->targetChar = tp;
            if ( id >= 6 )
            {
                ccWordsPlay( id, cp );
            }
        }
        sp->unwired = 0;
        if ( id < 6 || ( sp->skillType & 0x70000 ) )
        {
            sp->holdFlag = 0;
        }
        else
        {
            sp->holdFlag = 1;
        }
        if ( type == 0 && ( cp->base->type & 0x5 ) && xnote_ccs && ccGetSkillParam( id )->filename )
        {
            sp->nTrack = new ccAnm;
            sp->nCcs = ccStream::GetCCSAdrs( ccGetSkillParam( id )->filename );
            strcpy( name, "ANM_" );
            strcat( name, ccGetSkillParam( id )->filename );
            sp->nTrack->SetAnm( (ccAnmChunk *)sp->nCcs->GetChunkAdrsF( name, 0 ), 0 );
            sp->nTrack->SetNoteProcess( ccSkillCheckNote );
        }
        if ( id != 1 && !( sp->skillType & 0x70000 ) && ( type == 0 || type == 2 ) && ( cp->base->type & 0x5 ) &&
             ccCheckTarget( tp ) && ( tp->base->type & 0xe0 ) )
        {
            if ( tp->base->type & 0x60 )
            {
                tbt = &( (ccEnemyParam *)tp->personality )->real.battleAbility;
                tbtElm = &ccGetEnemyParam( tp->base->id )->elm.battleAbility;
                adef = ccGetEnemyParam( tp->base->id )->Exdefense;
            }
            else if ( tp->base->type & 0x80 )
            {
                tbt = &( (ccBossParam *)tp->personality )->real.battleAbility;
                tbtElm = &ccGetBossParam( tp->base->id )->elm.battleAbility;
                adef = ccGetBossParam( tp->base->id )->Exdefense;
            }
            else
            {
                // an enemy-class target that is neither enemy nor boss: no resistance roll
                goto end;
            }
            if ( !( adef & 1 ) || !( sp->skillType & 1 ) || tbt->pDef < tbtElm->pDef )
            {
                if ( !( adef & 2 ) || !( sp->skillType & 2 ) || tbt->mDef < tbtElm->mDef )
                {
                    atr = ccSkillAttributeCheck( ccGetSkillParam( id ) );
                    if ( atr != -1 && atr == tp->CheckCharAttribute( 1 ) )
                    {
                        if ( ( rand() >> 3 ) % 100 < 50 )
                        {
                            sp->acFlag = 1;
                        }
                    }
                }
            }
        }
    }
end:
    return sp;
}

/*
================
ccSkillEntryCheck
================
*/
int ccSkillEntryCheck( ccSkill *ptr )
{
    ccSkill *sp;

    for ( sp = SkillEntryTop; sp; sp = sp->next )
    {
        if ( sp == ptr )
            return 1;
    }
    return 0;
}

/*
================
ccSkill::ccSkill
================
*/
ccSkill::ccSkill( int snum )
{
    int i;

    ID = snum;
    next = 0;
    param = 0;
    clump = 0;
    nCcs = 0;
    nTrack = 0;
    type = 0;
    endFlag = 0;
    conFlag = 0;
    unwired = 0;
    holdFlag = 0;
    successFlag = 0;
    acFlag = 0;
    level = 0;
    count = 0;
    trigger = 0;
    step = 0;
    effNum = 0;
    atkCnt = 0;
    tempCnt = 0;
    skillType = 0;
    tType = 0;
    cParam = 0;
    ccVu0ClearVector( cPos );
    ccVu0ZeroVector( cDirc );
    cHeight = 200.0f;
    ccVu0ClearVector( tPos );
    creator = 0;
    target = 0;
    for ( i = 0; i < 8; i++ )
    {
        effPtr[i] = 0;
    }
    if ( SkillEntryTop == 0 )
    {
        SkillEntryTop = this;
    }
    if ( SkillEntryTail )
    {
        SkillEntryTail->next = this;
    }
    SkillEntryTail = this;
    SkillEntryNum++;
    m_effElm = 0;
}

/*
================
ccSkill::~ccSkill
================
*/
#ifdef NON_MATCHING // 005730f0 __dt__7ccSkillFv OPEN: 14 of 55 words, control flow: retail tests nTrack before the ccAnm destructor call; adding the test moves the list-walk loop (35 words)
ccSkill::~ccSkill()
{
    ccSkill *sp;

    delete nTrack;
    if ( SkillEntryTop == this )
    {
        SkillEntryTop = next;
        if ( next == 0 )
        {
            SkillEntryTail = 0;
        }
    }
    else
    {
        for ( sp = SkillEntryTop; sp->next != this; sp = sp->next )
            ;
        sp->next = next;
        if ( SkillEntryTail == this )
        {
            SkillEntryTail = sp;
        }
    }
    SkillEntryNum--;
}
#endif

/*
================
ccSkill::Main
================
*/
int ccSkill::Main()
{
    int flag;

    if ( endFlag )
    {
        return endFlag;
    }
    if ( creator && ( !ccCheckTarget( creator ) || ( creator->condition.dead != 0 && creator->condition.dead != 1 ) ) )
    {
        if ( ID == 1 )
        {
            creator->skillID = 0;
            creator->skillStatus = 0;
        }
        creator = 0;
    }
    if ( creator && ccCheckTarget( creator ) )
    {
        sceVu0CopyVector( cPos, creator->pos );
        sceVu0CopyVector( cDirc, creator->dirc );
    }
    if ( type == 0 || type == 2 )
    {
        if ( !ccCheckTarget( creator ) || creator->condition.dead != 0 )
        {
            if ( ccGetSkillParam( ID )->type & 1 )
            {
                endFlag = 3;
                return endFlag;
            }
        }
    }
    if ( target )
    {
        if ( ccCheckTarget( target ) )
        {
            if ( target->condition.dead == 0 || ( ccGetSkillParam( ID )->type & 0x4000 ) || ID == 180 || nTrack || ID == 1 )
            {
                sceVu0CopyVector( tPos, target->pos );
            }
            else
            {
                endFlag = 1;
                if ( creator && ( type == 0 || type == 2 ) )
                {
                    creator->skillID = 0;
                    creator->skillStatus = 0;
                }
                return endFlag;
            }
        }
        else if ( !( ccGetSkillParam( ID )->type & 0x4000 ) && !nTrack && ID != 1 )
        {
            endFlag = 1;
            if ( creator && ( type == 0 || type == 2 ) )
            {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
            return endFlag;
        }
        else
        {
            target = 0;
        }
    }
    if ( nTrack )
    {
        flag = nTrack->AnimateForward();
        nowSkillPtr = this;
        nTrack->NoteProcess();
        if ( flag )
        {
            if ( creator && ( type == 0 || type == 2 ) )
            {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
            endFlag = 1;
            holdFlag = 0;
        }
    }
    if ( conFlag )
    {
        ConditionModifySystem();
    }
    else if ( ccSkillCheckType( ID ) == 0 )
    {
        if ( ID == 1 )
        {
            if ( creator && ccCheckTarget( creator ) && endFlag == 1 )
            {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
        else
        {
            if ( creator && ccCheckTarget( creator ) && ( creator->base->type & 0x20 ) )
            {
                endFlag = 1;
            }
            if ( count >= 450 )
            {
                if ( creator && ccCheckTarget( creator ) )
                {
                    creator->skillID = 0;
                    creator->skillStatus = 0;
                }
                endFlag = 1;
                holdFlag = 0;
            }
        }
    }
    else if ( skillType & 2 )
    {
        switch ( ID )
        {
            case 150:
            case 151:
            case 152:
            case 153:
            case 154:
            case 155:
            case 295:
                HealingSystem();
                break;
            case 178:
            case 179:
            case 180:
                RecoverySystem();
                break;
            case 197:
            case 198:
            case 199:
            case 200:
            case 209:
            case 210:
            case 211:
            case 212:
            case 229:
            case 230:
            case 231:
            case 232:
            case 241:
            case 242:
            case 243:
            case 244:
            case 261:
            case 262:
            case 263:
            case 264:
                TornadoSystem();
                break;
            case 193:
            case 194:
            case 195:
            case 196:
            case 225:
            case 226:
            case 227:
            case 228:
            case 257:
            case 258:
            case 259:
            case 260:
            case 273:
            case 274:
            case 275:
            case 276:
                FallSystem();
                break;
            case 213:
            case 214:
            case 215:
            case 216:
            case 233:
            case 234:
            case 235:
            case 236:
            case 245:
            case 246:
            case 247:
            case 248:
            case 265:
            case 266:
            case 267:
            case 268:
            case 277:
            case 278:
            case 279:
            case 280:
                ConvergenceSystem();
                break;
            case 201:
            case 202:
            case 203:
            case 204:
            case 217:
            case 218:
            case 219:
            case 220:
            case 249:
            case 250:
            case 251:
            case 252:
            case 281:
            case 282:
            case 283:
            case 284:
                UpheavalSystem();
                break;
            case 205:
            case 206:
            case 207:
            case 208:
            case 221:
            case 222:
            case 223:
            case 224:
            case 237:
            case 238:
            case 239:
            case 240:
            case 253:
            case 254:
            case 255:
            case 256:
            case 269:
            case 270:
            case 271:
            case 272:
            case 285:
            case 286:
            case 287:
            case 288:
            case 289:
            case 290:
            case 291:
            case 292:
            case 293:
            case 294:
                SummonsSystem();
                break;
        default:
            if ( creator && ccCheckTarget( creator ) && ( type == 0 || type == 2 ) && ( creator->base->type & 0x5 ) )
            {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
            endFlag = 1;
            break;
        }
    }
    else if ( ID )
    {
        endFlag = 1;
    }
    if ( holdFlag )
    {
        if ( ccCheckTarget( target ) )
        {
            ccSkillHold( creator, target, ID );
        }
        else
        {
            ccSkillHold( creator, tPos, tType, ID );
        }
    }
    count++;
    return endFlag;
}

/*
================
ccSkill::NoteEventAffect
================
*/
void ccSkill::NoteEventAffect( unsigned int a )
{
    short p1 = 0; // the debug info records p1..p3; nothing reads them
    short p2 = 0;
    short p3 = 0;

    switch ( a )
    {
    case 1:
    case 3:
        if ( ccCheckTarget( target ) && target->condition.dead == 0 )
        {
            ccSkillDamage( creator, target, acFlag, ID );
        }
        else
        {
            ccSkillDamage( creator, tPos, tType, ID );
        }
        break;
    case 2:
    case 4:
        if ( ccCheckTarget( target ) )
        {
            target->EntryAffect( creator, a, 1, 0, 0 );
        }
        break;
    case 5:
        holdFlag = 1;
        break;
    case 6:
        holdFlag = 0;
        break;
    }
}

/*
================
ccSkillCheckNote
================
*/
#ifdef NON_MATCHING // 00573a10 ccSkillCheckNote__FP9ccAnmNote OPEN: 53 of 55 words, register/schedule: retail loads nowSkillPtr and ccGetSkillParam(ID)->type&0xfc before the switch
void ccSkillCheckNote( ccAnmNote *note )
{
    switch ( note->event )
    {
    case 0x8002:
        effPhysicalSkillHitShockWave( nowSkillPtr->tPos, ccGetSkillParam( nowSkillPtr->ID )->type & 0xfc );
        break;
    case 0x8003:
        break;
    case 0x8005:
        nowSkillPtr->NoteEventAffect( note->param );
        break;
    case 1:
    case 2:
        if ( nowSkillPtr->creator->base->type & 7 )
        {
            ccSeSetParamSPC( note->param, nowSkillPtr->creator );
        }
        break;
    }
}
#endif

/*
================
ccSkillCheckTypeAttribute
================
*/
int ccSkillCheckTypeAttribute( int type )
{
    int result;

    result = 0;
    if ( type & 4 )
        result = 2;
    else if ( type & 8 )
        result = 3;
    else if ( type & 0x10 )
        result = 4;
    else if ( type & 0x20 )
        result = 5;
    else if ( type & 0x40 )
        result = 6;
    else if ( type & 0x80 )
        result = 7;
    return result;
}

/*
================
ccSkillCheckType
================
*/
int ccSkillCheckType( int id )
{
    if ( id == 1 )
        return 0;
    return _ccSkillCheckType( ccGetSkillParam( id )->type );
}

/*
================
ccSkillCheckType
================
*/
int ccSkillCheckType( ccSkillParam *param )
{
    if ( param == ccGetSkillParam( 1 ) )
        return 0;
    return _ccSkillCheckType( param->type );
}

/*
================
_ccSkillCheckType
================
*/
int _ccSkillCheckType( int type )
{
    if ( type & 1 )
    {
        return ( type & 0x1c00 ) ? 0 : -1;
    }
    if ( type & 2 )
    {
        if ( type & 0x40000 )
            return 3;
        if ( type & 0x10000 )
            return 2;
        return ( type & 0x20000 ) ? -2 : 1;
    }
    return -1;
}

/*
================
ccGetArmsEffectAttribute
================
*/
int ccGetArmsEffectAttribute( int a )
{
    switch ( a )
    {
    case 2:
        return 40;
    case 3:
        return 41;
    case 4:
        return 42;
    case 5:
        return 43;
    case 6:
        return 44;
    case 7:
        return 45;
    default:
        return 0;
    }
}

// invented helper (name not recorded): its leading skill ID is evaluated before the
// skill's param and acFlag, as in retail
static inline int ccSkillDamageH( int sid, ccChar *attacker, ccChar *target, ccSkill *sp )
{
    return ccSkillDamage( attacker, target, sp->param, sp->acFlag, sid );
}

/*
================
ccSkillDamage
================
*/
int ccSkillDamage( ccChar *attacker, ccChar *target, ccSkill *sp )
{
    if ( !ccSkillEntryCheck( sp ) )
        return 0;
    return ccSkillDamageH( sp->ID, attacker, target, sp );
}

/*
================
ccSkillDamage
================
*/
int ccSkillDamage( ccChar *attacker, ccChar *target, ccSkillParam *skillParam, int skillID )
{
    short acFlag = 0;

    return ccSkillDamage( attacker, target, skillParam, acFlag, skillID );
}

/*
================
ccSkillDamage
================
*/
int ccSkillDamage( ccChar *attacker, ccChar *target, short &acFlag, int skillID )
{
    return ccSkillDamage( attacker, target, ccGetSkillParam( skillID ), acFlag, skillID );
}

/*
================
ccSkillDamage
================
*/
int ccSkillDamage( ccChar *attacker, ccChar *target, ccSkillParam *skillParam, short &acFlag, int sid )
{
    struct S
    {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    short damage;
    float dmgRate;
    float range;
    int hitRate;
    int halfDmgFlag;
    int result;
    int rType;
    int tType;
    S *s;
    ccChar *cmnd;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    result = 0;
    hitRate = -1;
    if ( !ccCheckTarget( attacker ) || ( attacker->condition.dead != 0 && attacker->condition.dead != 1 ) ||
         !ccCheckTarget( target ) || target->condition.dead != 0 )
    {
        ccSys->spadAdrs = (unsigned int)s;
        return 0;
    }
    halfDmgFlag = skillParam->type & 0x8000;
    rType = skillParam->type & 0x2000;
    tType = target->base->type;
    range = skillParam->targetRange;
    if ( range > 0.0f )
    {
        if ( rType )
        {
            sceVu0CopyVector( s->pos0, attacker->posP );
        }
        else
        {
            sceVu0CopyVector( s->pos0, target->posP );
        }
        if ( tType & 0x6 )
        {
            cmnd = cmndPcRoot;
        }
        else if ( tType & 0xe0 )
        {
            cmnd = cmndEneRoot;
        }
        else
        {
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        for ( ; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( ( tType & cmnd->base->type ) && cmnd->condition.dead == 0 )
            {
                sceVu0CopyVector( s->pos1, cmnd->posP );
                sceVu0SubVector( s->pos1, s->pos1, s->pos0 );
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) ) - cmnd->GetBaseParam()->width;
                if ( s->dist <= range )
                {
                    if ( target == cmnd && acFlag == 1 )
                    {
                        ccParticleAttributeCritical( target );
                        if ( attacker->base->id )
                        {
                            static_cast<ccSpcChar *>( attacker )->ai->ChatMessageAttributeCritical();
                        }
                        hitRate = 100;
                        acFlag = -1;
                    }
                    if ( acFlag && target == cmnd )
                    {
                        dmgRate = 2.0f;
                    }
                    else if ( halfDmgFlag && target != cmnd )
                    {
                        dmgRate = 0.5f;
                    }
                    else
                    {
                        dmgRate = 1.0f;
                    }
                    damage = attacker->CalcBattleDamage( cmnd, skillParam, dmgRate, hitRate );
                    cmnd->EntryAffect( attacker, 1, damage, sid, 0 );
                    if ( target == cmnd && ( attacker->base->type & 0x6 ) && attacker->base->id &&
                         static_cast<ccSpcChar *>( attacker )->partyFlag && static_cast<ccSpcChar *>( attacker )->ai &&
                         ( target->base->type & 0xe0 ) )
                    {
                        static_cast<ccSpcChar *>( attacker )->ai->ChatMessageAttack( target, damage, sid );
                    }
                    result++;
                }
            }
        }
    }
    else
    {
        if ( acFlag == 1 )
        {
            ccParticleAttributeCritical( target );
            if ( attacker->base->id )
            {
                static_cast<ccSpcChar *>( attacker )->ai->ChatMessageAttributeCritical();
            }
            hitRate = 100;
            acFlag = -1;
        }
        if ( acFlag )
        {
            dmgRate = 2.0f;
        }
        else
        {
            dmgRate = 1.0f;
        }
        damage = attacker->CalcBattleDamage( target, skillParam, dmgRate, hitRate );
        target->EntryAffect( attacker, 1, damage, sid, 0 );
        if ( ( attacker->base->type & 0x6 ) && attacker->base->id && static_cast<ccSpcChar *>( attacker )->partyFlag &&
             static_cast<ccSpcChar *>( attacker )->ai && ( target->base->type & 0xe0 ) )
        {
            static_cast<ccSpcChar *>( attacker )->ai->ChatMessageAttack( target, damage, sid );
        }
        result = 1;
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}

/*
================
ccSkillDamage
================
*/
int ccSkillDamage( ccChar *attacker, float *tPos, int tType, int skillID )
{
    return ccSkillDamage( attacker, tPos, tType, ccGetSkillParam( skillID ), skillID );
}

/*
================
ccSkillDamage
================
*/
#ifdef NON_MATCHING // 005743c0 ccSkillDamage__FP6ccCharPfiP12ccSkillParami OPEN: 11 of 160 words, register/schedule: cmnd takes tPos's saved register (s2) where retail gives it s3 and puts the cmnd->base temporary in tPos's s2
int ccSkillDamage( ccChar *attacker, float *tPos, int tType, ccSkillParam *skillParam, int sid )
{
    struct S
    {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    short damage;
    float range;
    int halfDmgFlag;
    int result;
    int rType;
    S *s;
    ccChar *cmnd;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    result = 0;
    if ( !ccCheckTarget( attacker ) || ( attacker->condition.dead != 0 && attacker->condition.dead != 1 ) )
    {
        ccSys->spadAdrs = (unsigned int)s;
        return 0;
    }
    halfDmgFlag = skillParam->type & 0x8000;
    rType = skillParam->type & 0x2000;
    range = skillParam->targetRange;
    if ( range > 0.0f )
    {
        if ( rType )
        {
            sceVu0CopyVector( s->pos0, attacker->posP );
        }
        else
        {
            ccTransPosW2P( s->pos0, tPos );
        }
        if ( tType & 0x6 )
        {
            cmnd = cmndPcRoot;
        }
        else if ( tType & 0xe0 )
        {
            cmnd = cmndEneRoot;
        }
        else
        {
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        for ( ; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( ( tType & cmnd->base->type ) && cmnd->condition.dead == 0 )
            {
                sceVu0CopyVector( s->pos1, cmnd->posP );
                sceVu0SubVector( s->pos1, s->pos1, s->pos0 );
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) ) - cmnd->GetBaseParam()->width;
                if ( s->dist <= range )
                {
                    damage = attacker->CalcBattleDamage( cmnd, skillParam, halfDmgFlag ? 0.5f : 1.0f, -1 );
                    cmnd->EntryAffect( attacker, 1, damage, sid, 0 );
                    result++;
                }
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
ccSkillDamage2
================
*/
int ccSkillDamage2( ccChar *attacker, ccChar *target, float *tPos, int tType, short &acFlag, int skillID )
{
    return ccSkillDamage2( attacker, target, tPos, tType, ccGetSkillParam( skillID ), acFlag, skillID );
}

/*
================
ccSkillDamage2
================
*/
int ccSkillDamage2( ccChar *attacker, ccChar *target, float *tPos, int tType, ccSkillParam *skillParam, short &acFlag, int sid )
{
    struct S
    {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    short damage;
    float dmgRate;
    float range;
    int hitRate;
    int halfDmgFlag;
    int result;
    int rType;
    S *s;
    ccChar *cmnd;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    result = 0;
    hitRate = -1;
    if ( !ccCheckTarget( attacker ) || ( attacker->condition.dead != 0 && attacker->condition.dead != 1 ) )
    {
        ccSys->spadAdrs = (unsigned int)s;
        return 0;
    }
    halfDmgFlag = skillParam->type & 0x8000;
    rType = skillParam->type & 0x2000;
    range = skillParam->targetRange;
    if ( range > 0.0f )
    {
        if ( rType )
        {
            sceVu0CopyVector( s->pos0, attacker->posP );
        }
        else
        {
            ccTransPosW2P( s->pos0, tPos );
        }
        if ( tType & 0x6 )
        {
            cmnd = cmndPcRoot;
        }
        else if ( tType & 0xe0 )
        {
            cmnd = cmndEneRoot;
        }
        else
        {
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        for ( ; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( ( tType & cmnd->base->type ) && cmnd->condition.dead == 0 )
            {
                sceVu0CopyVector( s->pos1, cmnd->posP );
                sceVu0SubVector( s->pos1, s->pos1, s->pos0 );
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) ) - cmnd->GetBaseParam()->width;
                if ( s->dist <= range )
                {
                    if ( target == cmnd && ccCheckTarget( target ) && acFlag == 1 )
                    {
                        ccParticleAttributeCritical( target );
                        if ( attacker->base->id )
                        {
                            static_cast<ccSpcChar *>( attacker )->ai->ChatMessageAttributeCritical();
                        }
                        hitRate = 100;
                        acFlag = -1;
                    }
                    if ( acFlag && target == cmnd )
                    {
                        dmgRate = 2.0f;
                    }
                    else if ( halfDmgFlag && target != cmnd )
                    {
                        dmgRate = 0.5f;
                    }
                    else
                    {
                        dmgRate = 1.0f;
                    }
                    damage = attacker->CalcBattleDamage( cmnd, skillParam, dmgRate, hitRate );
                    cmnd->EntryAffect( attacker, 1, damage, sid, 0 );
                    if ( target == cmnd && ( attacker->base->type & 0x6 ) && attacker->base->id &&
                         static_cast<ccSpcChar *>( attacker )->partyFlag && static_cast<ccSpcChar *>( attacker )->ai &&
                         ( target->base->type & 0xe0 ) )
                    {
                        static_cast<ccSpcChar *>( attacker )->ai->ChatMessageAttack( target, damage, sid );
                    }
                    result++;
                }
            }
        }
    }
    else if ( ccCheckTarget( target ) )
    {
        if ( acFlag == 1 )
        {
            ccParticleAttributeCritical( target );
            if ( attacker->base->id )
            {
                static_cast<ccSpcChar *>( attacker )->ai->ChatMessageAttributeCritical();
            }
            hitRate = 100;
            acFlag = -1;
        }
        if ( acFlag )
        {
            dmgRate = 2.0f;
        }
        else
        {
            dmgRate = 1.0f;
        }
        damage = attacker->CalcBattleDamage( target, skillParam, dmgRate, hitRate );
        target->EntryAffect( attacker, 1, damage, sid, 0 );
        if ( ( attacker->base->type & 0x6 ) && attacker->base->id && static_cast<ccSpcChar *>( attacker )->partyFlag &&
             static_cast<ccSpcChar *>( attacker )->ai && ( target->base->type & 0xe0 ) )
        {
            static_cast<ccSpcChar *>( attacker )->ai->ChatMessageAttack( target, damage, sid );
        }
        result = 1;
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}

/*
================
ccSkillRecovery
================
*/
int ccSkillRecovery( ccChar *creator, ccChar *target, int id, int param )
{
    struct S
    {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    float range;
    int recovery;
    int result;
    S *s;
    int tType;
    int rType;
    ccSkillParam *skillParam;
    ccChar *cmnd;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    result = 0;
    if ( !creator || !ccCheckTarget( creator ) || creator->condition.dead != 0 )
    {
        ccSys->spadAdrs = (unsigned int)s;
        return 0;
    }
    skillParam = ccGetSkillParam( id );
    tType = creator->base->type;
    rType = skillParam->type & 0x2000;
    range = skillParam->targetRange;
    if ( range > 0.0f )
    {
        if ( rType )
        {
            sceVu0CopyVector( s->pos0, creator->posP );
        }
        else
        {
            sceVu0CopyVector( s->pos0, target->posP );
        }
        if ( tType & 0x6 )
        {
            cmnd = cmndPcRoot;
        }
        else if ( tType & 0xe0 )
        {
            cmnd = cmndEneRoot;
        }
        else
        {
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        for ( ; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( ( tType & cmnd->base->type ) && cmnd->condition.dead == 0 )
            {
                sceVu0CopyVector( s->pos1, cmnd->posP );
                sceVu0SubVector( s->pos1, s->pos1, s->pos0 );
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) ) - cmnd->GetBaseParam()->width;
                if ( s->dist <= range )
                {
                    switch ( id )
                    {
                    case 150:
                    case 153:
                        recovery = 150;
                        break;
                    case 151:
                    case 154:
                        recovery = 400;
                        break;
                    case 152:
                    case 155:
                        recovery = cmnd->maxHP;
                        break;
                    case 295:
                        recovery = param;
                        break;
                    }
                    cmnd->EntryAffect( creator, 7, recovery, 0, 0 );
                    effHealSkill( cmnd, id );
                    result++;
                }
            }
        }
    }
    else
    {
        switch ( id )
        {
        case 150:
        case 153:
            recovery = 150;
            break;
        case 151:
        case 154:
            recovery = 400;
            break;
        case 152:
        case 155:
            recovery = target->maxHP;
            break;
        case 295:
            recovery = param;
            break;
        }
        target->EntryAffect( creator, 7, recovery, 0, 0 );
        effHealSkill( target, id );
        result = 1;
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}

/*
================
ccSkillRecovery
================
*/
int ccSkillRecovery( ccChar *creator, float *tPos, int id, int param )
{
    struct S
    {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    float range;
    int recovery;
    int result;
    S *s;
    int tType;
    int rType;
    ccSkillParam *skillParam;
    ccChar *cmnd;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    result = 0;
    if ( !creator || !ccCheckTarget( creator ) || creator->condition.dead != 0 )
    {
        ccSys->spadAdrs = (unsigned int)s;
        return 0;
    }
    skillParam = ccGetSkillParam( id );
    tType = creator->base->type;
    rType = skillParam->type & 0x2000;
    range = skillParam->targetRange;
    if ( range > 0.0f )
    {
        if ( rType )
        {
            sceVu0CopyVector( s->pos0, creator->posP );
        }
        else
        {
            ccTransPosW2P( s->pos0, tPos );
        }
        if ( tType & 0x6 )
        {
            cmnd = cmndPcRoot;
        }
        else if ( tType & 0xe0 )
        {
            cmnd = cmndEneRoot;
        }
        else
        {
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        for ( ; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( ( tType & cmnd->base->type ) && cmnd->condition.dead == 0 )
            {
                sceVu0CopyVector( s->pos1, cmnd->posP );
                sceVu0SubVector( s->pos1, s->pos1, s->pos0 );
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) ) - cmnd->GetBaseParam()->width;
                if ( s->dist <= range )
                {
                    switch ( id )
                    {
                    case 150:
                    case 153:
                        recovery = 150;
                        break;
                    case 151:
                    case 154:
                        recovery = 400;
                        break;
                    case 152:
                    case 155:
                        recovery = cmnd->maxHP;
                        break;
                    case 295:
                        recovery = param;
                        break;
                    }
                    cmnd->EntryAffect( creator, 7, recovery, 0, 0 );
                    effHealSkill( cmnd, id );
                    result++;
                }
            }
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}

/*
================
ccSkillHold
================
*/
int ccSkillHold( ccChar *attacker, ccChar *target, int skillID )
{
    return ccSkillHold( attacker, target, ccGetSkillParam( skillID ) );
}

/*
================
ccSkillHold
================
*/
int ccSkillHold( ccChar *attacker, ccChar *target, ccSkillParam *skillParam )
{
    struct S
    {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    float range;
    int result;
    S *s;
    int rType;
    int tType;
    ccChar *cmnd;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    result = 0;
    rType = skillParam->type & 0x2000;
    tType = target->base->type;
    range = skillParam->targetRange;
    if ( range > 0.0f )
    {
        if ( rType )
        {
            sceVu0CopyVector( s->pos0, attacker->posP );
        }
        else
        {
            sceVu0CopyVector( s->pos0, target->posP );
        }
        if ( tType & 0x6 )
        {
            cmnd = cmndPcRoot;
        }
        else if ( tType & 0xe0 )
        {
            cmnd = cmndEneRoot;
        }
        else
        {
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        for ( ; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( ( tType & cmnd->base->type ) && cmnd->condition.dead == 0 )
            {
                sceVu0CopyVector( s->pos1, cmnd->posP );
                sceVu0SubVector( s->pos1, s->pos1, s->pos0 );
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) ) - cmnd->GetBaseParam()->width;
                if ( s->dist <= range )
                {
                    cmnd->EntryAffect( attacker, 5, 0, 0, 0 );
                    result++;
                }
            }
        }
    }
    else
    {
        target->EntryAffect( attacker, 5, 0, 0, 0 );
        result = 1;
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}

/*
================
ccSkillHold
================
*/
int ccSkillHold( ccChar *caster, float *tPos, int tType, int skillID )
{
    return ccSkillHold( caster, tPos, tType, ccGetSkillParam( skillID ) );
}

/*
================
ccSkillHold
================
*/
int ccSkillHold( ccChar *caster, float *tPos, int tType, ccSkillParam *skillParam )
{
    struct S
    {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    float range;
    int result;
    S *s;
    int rType;
    ccChar *cmnd;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    result = 0;
    rType = skillParam->type & 0x2000;
    range = skillParam->targetRange;
    if ( range > 0.0f )
    {
        if ( rType )
        {
            sceVu0CopyVector( s->pos0, caster->posP );
        }
        else
        {
            ccTransPosW2P( s->pos0, tPos );
        }
        if ( tType & 0x6 )
        {
            cmnd = cmndPcRoot;
        }
        else if ( tType & 0xe0 )
        {
            cmnd = cmndEneRoot;
        }
        else
        {
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        for ( ; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( ( tType & cmnd->base->type ) && cmnd->condition.dead == 0 )
            {
                sceVu0CopyVector( s->pos1, cmnd->posP );
                sceVu0SubVector( s->pos1, s->pos1, s->pos0 );
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) ) - cmnd->GetBaseParam()->width;
                if ( s->dist <= range )
                {
                    cmnd->EntryAffect( caster, 5, 0, 0, 0 );
                    result++;
                }
            }
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}

/*
================
ccSkillModifyCondition
================
*/
#ifdef NON_MATCHING // 005756f0 ccSkillModifyCondition__FP6ccCharP6ccChariii OPEN: 22 of 213 words, register/schedule: cmnd and the cmnd->base temporary, tType and item take their saved registers the other way round (as in the tPos version)
int ccSkillModifyCondition( ccChar *caster, ccChar *target, int skillID, int item, int successFlag )
{
    struct S
    {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    int tType;
    float range;
    int result;
    S *s;
    ccChar *cmnd;
    int eType;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    result = 0;
    tType = target->base->type;
    range = ccGetSkillParam( skillID )->targetRange;
    eType = ( item == 2 ) ? 1 : 0;
    if ( range > 0.0f )
    {
        sceVu0CopyVector( s->pos0, target->posP );
        if ( tType & 0x6 )
        {
            cmnd = cmndPcRoot;
        }
        else if ( tType & 0xe0 )
        {
            cmnd = cmndEneRoot;
        }
        else
        {
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        for ( ; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( ( tType & cmnd->base->type ) && cmnd->condition.dead == 0 )
            {
                sceVu0CopyVector( s->pos1, cmnd->posP );
                sceVu0SubVector( s->pos1, s->pos1, s->pos0 );
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) ) - cmnd->GetBaseParam()->width;
                if ( s->dist <= range )
                {
                    if ( successFlag || ( item == 1 && ( skillID == 156 || skillID == 162 ) ) ||
                         ccCheckConditionSkillSuccess( cmnd, skillID ) )
                    {
                        _ccSkillModifyCondition( caster, cmnd, skillID );
                        effSkillStart( cmnd, skillID, eType, 1 );
                        result++;
                    }
                    else
                    {
                        sceVu0CopyVector( s->pos1, cmnd->pos );
                        ccEntryFlyFontNew( 2, -1, s->pos1, cmnd, 1.0f, 1.0f );
                    }
                }
            }
        }
    }
    else
    {
        if ( successFlag || ( item == 1 && ( skillID == 156 || skillID == 162 ) ) ||
             ccCheckConditionSkillSuccess( target, skillID ) )
        {
            _ccSkillModifyCondition( caster, target, skillID );
            effSkillStart( target, skillID, eType, 1 );
            result = 1;
        }
        else
        {
            sceVu0CopyVector( s->pos1, target->pos );
            ccEntryFlyFontNew( 2, -1, s->pos1, target, 1.0f, 1.0f );
        }
    }
    ccSys->spadAdrs = (unsigned int)s;
    return result;
}
#endif

/*
================
ccSkillModifyCondition
================
*/
#ifdef NON_MATCHING // 00575a50 ccSkillModifyCondition__FP6ccCharPfiiii OPEN: 14 of 166 words, register/schedule: cmnd and the cmnd->base temporary take s2/s3 the other way round (retail's temporary reuses tPos's register)
int ccSkillModifyCondition( ccChar *caster, float *tPos, int tType, int skillID, int item, int successFlag )
{
    struct S
    {
        float dist;
        sceVu0FVECTOR pos0;
        sceVu0FVECTOR pos1;
    };
    float range;
    int eType;
    int result;
    S *s;
    ccChar *cmnd;

    s = (S *)ccSys->spadAdrs;
    ccSys->spadAdrs = (unsigned int)( s + 1 );
    result = 0;
    range = ccGetSkillParam( skillID )->targetRange;
    eType = ( item == 2 ) ? 1 : 0;
    if ( range > 0.0f )
    {
        ccTransPosW2P( s->pos0, tPos );
        if ( tType & 0x6 )
        {
            cmnd = cmndPcRoot;
        }
        else if ( tType & 0xe0 )
        {
            cmnd = cmndEneRoot;
        }
        else
        {
            ccSys->spadAdrs = (unsigned int)s;
            return 0;
        }
        for ( ; cmnd; cmnd = cmnd->cmndLink )
        {
            if ( ( tType & cmnd->base->type ) && cmnd->condition.dead == 0 )
            {
                sceVu0CopyVector( s->pos1, cmnd->posP );
                sceVu0SubVector( s->pos1, s->pos1, s->pos0 );
                s->pos1[2] = 0.0f;
                s->pos1[3] = 1.0f;
                s->dist = sqrtf( sceVu0InnerProduct( s->pos1, s->pos1 ) ) - cmnd->GetBaseParam()->width;
                if ( s->dist <= range )
                {
                    if ( successFlag || ( item == 1 && ( skillID == 156 || skillID == 162 ) ) ||
                         ccCheckConditionSkillSuccess( cmnd, skillID ) )
                    {
                        _ccSkillModifyCondition( caster, cmnd, skillID );
                        effSkillStart( cmnd, skillID, eType, 1 );
                        result++;
                    }
                    else
                    {
                        sceVu0CopyVector( s->pos1, cmnd->pos );
                        ccEntryFlyFontNew( 2, -1, s->pos1, cmnd, 1.0f, 1.0f );
                    }
                }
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
_ccSkillModifyCondition
================
*/
void _ccSkillModifyCondition( ccChar *creator, ccChar *target, int ID )
{
    ccCharParamElement *baTemp;
    ccCharParamElement *baTime;
    ccCondition *cp;
    int charType;

    cp = &target->condition;
    if ( target->condition.dead == 0 )
    {
        charType = target->base->type;
        if ( charType & 0x60 )
        {
            baTemp = &( (ccEnemyParam *)target->personality )->temp;
            baTime = &( (ccEnemyParam *)target->personality )->time;
        }
        else if ( charType & 0x80 )
        {
            baTemp = &( (ccBossParam *)target->personality )->temp;
            baTime = &( (ccBossParam *)target->personality )->time;
        }
        else if ( charType & 0x7 )
        {
            baTemp = &( (ccSpcParam *)target->personality )->temp;
            baTime = &( (ccSpcParam *)target->personality )->time;
        }
        else
        {
            ccASSERT( 0 );
        }
        switch ( ID )
        {
        case 156:
            cp->poison = 5400;
            target->conditionNum = 0;
            target->EntryAffect( creator, 18, 0, ID, 0 );
            break;
        case 157:
            if ( cp->paralysis )
            {
                target->EntryAffect( creator, 3, -1, ID, 0 );
            }
            else
            {
                if ( charType & 0xe0 )
                {
                    cp->paralysis = 900;
                }
                else
                {
                    cp->paralysis = 450;
                }
                target->conditionNum = 1;
                target->EntryAffect( creator, 18, 0, ID, 0 );
            }
            break;
        case 158:
            if ( charType & 0xe0 )
            {
                cp->speed = 1800;
            }
            else
            {
                cp->speed = 900;
            }
            cp->speedValue = 0.5f;
            target->conditionNum = 2;
            target->EntryAffect( creator, 18, 0, ID, 0 );
            break;
        case 177:
            cp->speed = 9000;
            cp->speedValue = 1.75f;
            target->conditionNum = 22;
            target->EntryAffect( creator, 17, 0, ID, 0 );
            break;
        case 159:
            if ( cp->charm )
            {
                target->EntryAffect( creator, 3, -1, ID, 0 );
            }
            else
            {
                if ( charType & 0xe0 )
                {
                    cp->charm = 600;
                }
                else
                {
                    cp->charm = 300;
                }
                target->conditionNum = 3;
                target->EntryAffect( creator, 18, 0, ID, 0 );
            }
            break;
        case 161:
            if ( cp->confusion )
            {
                target->EntryAffect( creator, 3, -1, ID, 0 );
            }
            else
            {
                if ( charType & 0xe0 )
                {
                    cp->confusion = 600;
                }
                else
                {
                    cp->confusion = 300;
                }
                target->conditionNum = 4;
                target->EntryAffect( creator, 18, 0, ID, 0 );
            }
            break;
        case 160:
            if ( cp->sleep )
            {
                target->EntryAffect( creator, 3, -1, ID, 0 );
            }
            else
            {
                if ( charType & 0xe0 )
                {
                    cp->sleep = 900;
                }
                else
                {
                    cp->sleep = 450;
                }
                target->conditionNum = 5;
                target->EntryAffect( creator, 18, 0, ID, 0 );
            }
            break;
        case 162:
            cp->curse = 5400;
            target->conditionNum = 6;
            target->EntryAffect( creator, 18, 0, ID, 0 );
            break;
        case 163:
            if ( charType & 0xe0 )
            {
                baTime->battleAbility.pAtk = 1800;
            }
            else
            {
                baTime->battleAbility.pAtk = 900;
            }
            baTemp->battleAbility.pAtk = ccGetSkillParam( ID )->atk;
            target->conditionNum = 7;
            target->EntryAffect( creator, 18, 0, ID, 0 );
            break;
        case 181:
        case 298:
            baTemp->battleAbility.pAtk = ccGetSkillParam( ID )->atk;
            baTime->battleAbility.pAtk = 9000;
            target->conditionNum = 23;
            target->EntryAffect( creator, 17, 0, ID, 0 );
            break;
        case 164:
            if ( charType & 0xe0 )
            {
                baTime->battleAbility.pDef = 1800;
            }
            else
            {
                baTime->battleAbility.pDef = 900;
            }
            baTemp->battleAbility.pDef = ccGetSkillParam( ID )->atk;
            target->conditionNum = 8;
            target->EntryAffect( creator, 18, 0, ID, 0 );
            break;
        case 182:
        case 299:
            baTemp->battleAbility.pDef = ccGetSkillParam( ID )->atk;
            baTime->battleAbility.pDef = 9000;
            target->conditionNum = 24;
            target->EntryAffect( creator, 17, 0, ID, 0 );
            break;
        case 165:
            if ( charType & 0xe0 )
            {
                baTime->battleAbility.pHit = 1800;
            }
            else
            {
                baTime->battleAbility.pHit = 900;
            }
            baTemp->battleAbility.pHit = ccGetSkillParam( ID )->hit;
            target->conditionNum = 9;
            target->EntryAffect( creator, 18, 0, ID, 0 );
            break;
        case 183:
        case 300:
            baTemp->battleAbility.pHit = ccGetSkillParam( ID )->hit;
            baTime->battleAbility.pHit = 9000;
            target->conditionNum = 25;
            target->EntryAffect( creator, 17, 0, ID, 0 );
            break;
        case 166:
            if ( charType & 0xe0 )
            {
                baTime->battleAbility.mAtk = 1800;
            }
            else
            {
                baTime->battleAbility.mAtk = 900;
            }
            baTemp->battleAbility.mAtk = ccGetSkillParam( ID )->atk;
            target->conditionNum = 10;
            target->EntryAffect( creator, 18, 0, ID, 0 );
            break;
        case 184:
        case 301:
            baTemp->battleAbility.mAtk = ccGetSkillParam( ID )->atk;
            baTime->battleAbility.mAtk = 9000;
            target->conditionNum = 26;
            target->EntryAffect( creator, 17, 0, ID, 0 );
            break;
        case 167:
            if ( charType & 0xe0 )
            {
                baTime->battleAbility.mDef = 1800;
            }
            else
            {
                baTime->battleAbility.mDef = 900;
            }
            baTemp->battleAbility.mDef = ccGetSkillParam( ID )->atk;
            target->conditionNum = 11;
            target->EntryAffect( creator, 18, 0, ID, 0 );
            break;
        case 185:
        case 302:
            baTemp->battleAbility.mDef = ccGetSkillParam( ID )->atk;
            baTime->battleAbility.mDef = 9000;
            target->conditionNum = 27;
            target->EntryAffect( creator, 17, 0, ID, 0 );
            break;
        case 168:
            if ( charType & 0xe0 )
            {
                baTime->battleAbility.mHit = 1800;
            }
            else
            {
                baTime->battleAbility.mHit = 900;
            }
            baTemp->battleAbility.mHit = ccGetSkillParam( ID )->hit;
            target->conditionNum = 12;
            target->EntryAffect( creator, 18, 0, ID, 0 );
            break;
        case 186:
        case 303:
            baTemp->battleAbility.mHit = ccGetSkillParam( ID )->hit;
            baTime->battleAbility.mHit = 9000;
            target->conditionNum = 28;
            target->EntryAffect( creator, 17, 0, ID, 0 );
            break;
        case 169:
            if ( charType & 0xe0 )
            {
                baTime->attribute.soil = 1800;
            }
            else
            {
                baTime->attribute.soil = 900;
            }
            baTemp->attribute.soil = ccGetSkillParam( ID )->attribute.soil;
            target->conditionNum = 13;
            target->EntryAffect( creator, 18, 0, ID, 0 );
            break;
        case 187:
            baTemp->attribute.soil = ccGetSkillParam( ID )->attribute.soil;
            baTime->attribute.soil = 9000;
            target->conditionNum = 29;
            target->EntryAffect( creator, 17, 0, ID, 0 );
            break;
        case 170:
            if ( charType & 0xe0 )
            {
                baTime->attribute.water = 1800;
            }
            else
            {
                baTime->attribute.water = 900;
            }
            baTemp->attribute.water = ccGetSkillParam( ID )->attribute.water;
            target->conditionNum = 14;
            target->EntryAffect( creator, 18, 0, ID, 0 );
            break;
        case 188:
            baTemp->attribute.water = ccGetSkillParam( ID )->attribute.water;
            baTime->attribute.water = 9000;
            target->conditionNum = 30;
            target->EntryAffect( creator, 17, 0, ID, 0 );
            break;
        case 171:
            if ( charType & 0xe0 )
            {
                baTime->attribute.fire = 1800;
            }
            else
            {
                baTime->attribute.fire = 900;
            }
            baTemp->attribute.fire = ccGetSkillParam( ID )->attribute.fire;
            target->conditionNum = 15;
            target->EntryAffect( creator, 18, 0, ID, 0 );
            break;
        case 189:
            baTemp->attribute.fire = ccGetSkillParam( ID )->attribute.fire;
            baTime->attribute.fire = 9000;
            target->conditionNum = 31;
            target->EntryAffect( creator, 17, 0, ID, 0 );
            break;
        case 172:
            if ( charType & 0xe0 )
            {
                baTime->attribute.wind = 1800;
            }
            else
            {
                baTime->attribute.wind = 900;
            }
            baTemp->attribute.wind = ccGetSkillParam( ID )->attribute.wind;
            target->conditionNum = 16;
            target->EntryAffect( creator, 18, 0, ID, 0 );
            break;
        case 190:
            baTemp->attribute.wind = ccGetSkillParam( ID )->attribute.wind;
            baTime->attribute.wind = 9000;
            target->conditionNum = 32;
            target->EntryAffect( creator, 17, 0, ID, 0 );
            break;
        case 173:
            if ( charType & 0xe0 )
            {
                baTime->attribute.thunder = 1800;
            }
            else
            {
                baTime->attribute.thunder = 900;
            }
            baTemp->attribute.thunder = ccGetSkillParam( ID )->attribute.thunder;
            target->conditionNum = 17;
            target->EntryAffect( creator, 18, 0, ID, 0 );
            break;
        case 191:
            baTemp->attribute.thunder = ccGetSkillParam( ID )->attribute.thunder;
            baTime->attribute.thunder = 9000;
            target->conditionNum = 33;
            target->EntryAffect( creator, 17, 0, ID, 0 );
            break;
        case 174:
            if ( charType & 0xe0 )
            {
                baTime->attribute.dark = 1800;
            }
            else
            {
                baTime->attribute.dark = 900;
            }
            baTemp->attribute.dark = ccGetSkillParam( ID )->attribute.dark;
            target->conditionNum = 18;
            target->EntryAffect( creator, 18, 0, ID, 0 );
            break;
        case 192:
            baTemp->attribute.dark = ccGetSkillParam( ID )->attribute.dark;
            baTime->attribute.dark = 9000;
            target->conditionNum = 34;
            target->EntryAffect( creator, 17, 0, ID, 0 );
            break;
        case 175:
        case 296:
            cp->regeneHP = 5400;
            target->conditionNum = 20;
            target->EntryAffect( creator, 17, 0, ID, 0 );
            break;
        case 176:
        case 297:
            cp->regeneSP = 5400;
            target->conditionNum = 21;
            target->EntryAffect( creator, 17, 0, ID, 0 );
            break;
        }
    }
}

/*
================
ccSkill::ConditionModifySystem
================
*/
#ifdef NON_MATCHING // 00576c50 ConditionModifySystem__7ccSkillFv OPEN: 5 of 145 words, register/schedule: the clamped n takes a0 where retail gives it v1 (the first operand's register)
void ccSkill::ConditionModifySystem()
{
    int n;

    if ( ccCheckTarget( target ) && ( target->condition.dead == 0 || ID == 180 ) && count == 0 )
    {
        if ( type == 1 || ( ccCheckTarget( creator ) && creator->condition.dead == 0 ) )
        {
            if ( ccCheckTarget( target ) )
            {
                ccSkillModifyCondition( creator, target, ID, type, successFlag );
            }
            else
            {
                ccSkillModifyCondition( creator, tPos, tType, ID, type, successFlag );
            }
            if ( ccCheckTarget( creator ) && type == 0 && ( creator->base->type & 0x5 ) && ( skillType & 0x50000 ) )
            {
                n = creator->GetSP() - ccGetSkillParam( ID )->cost;
                if ( n < 0 )
                {
                    n = 0;
                }
                creator->SP = n;
            }
        }
    }
    if ( creator && ( type == 0 || type == 2 ) && ( creator->base->type & 0x85 ) )
    {
        if ( static_cast<ccSpcChar *>( creator )->anmFlag || ( creator->base->type & 0x80 ) )
        {
            creator->skillID = 0;
            creator->skillStatus = 0;
            endFlag = 1;
        }
    }
    else
    {
        endFlag = 1;
    }
}
#endif

/*
================
ccSkill::HealingSystem
================
*/
#ifdef NON_MATCHING // 00576ea0 HealingSystem__7ccSkillFv OPEN: 5 of 116 words, register/schedule: the clamped n takes a0 where retail gives it v1 (the first operand's register), as in ConditionModifySystem
void ccSkill::HealingSystem()
{
    int n;
    int START;

    START = 75;
    if ( type == 1 || count == START )
    {
        if ( target && ccCheckTarget( target ) )
        {
            ccSeOn3D( START, tPos );
            if ( ID == 295 )
            {
                if ( target && ccCheckTarget( target ) )
                {
                    ccSkillRecovery( creator, target, ID, cParam );
                }
                else
                {
                    ccSkillRecovery( creator, tPos, ID, cParam );
                }
            }
            else
            {
                if ( target && ccCheckTarget( target ) )
                {
                    ccSkillRecovery( creator, target, ID, 0 );
                }
                else
                {
                    ccSkillRecovery( creator, tPos, ID, 0 );
                }
            }
        }
        if ( creator && ( type == 0 || type == 2 ) )
        {
            if ( type == 0 )
            {
                n = creator->GetSP() - ccGetSkillParam( ID )->cost;
                if ( n < 0 )
                {
                    n = 0;
                }
                creator->SP = n;
            }
            creator->skillID = 0;
            creator->skillStatus = 0;
        }
        endFlag = 1;
    }
}
#endif

/*
================
ccSkill::RecoverySystem
================
*/
#ifdef NON_MATCHING // 00577070 RecoverySystem__7ccSkillFv OPEN: 5 of 305 words, register/schedule: the clamped n takes a0 where retail gives it v1, as in HealingSystem
void ccSkill::RecoverySystem()
{
    int n;
    ccCharParamElement *baTemp;
    ccCharParamElement *baTime;
    int affect;
    int charType;
    ccCondition *cp;

    affect = 0;
    if ( ccCheckTarget( target ) && ( target->condition.dead == 0 || ID == 180 ) )
    {
        if ( count == 0 && ccCheckConditionSkillSuccess( target, ID ) )
        {
            cp = &target->condition;
            charType = target->base->type;
            if ( charType & 0x60 )
            {
                baTemp = &( (ccEnemyParam *)target->personality )->temp;
                baTime = &( (ccEnemyParam *)target->personality )->time;
            }
            else if ( charType & 0x80 )
            {
                baTemp = &( (ccBossParam *)target->personality )->temp;
                baTime = &( (ccBossParam *)target->personality )->time;
            }
            else if ( charType & 0x7 )
            {
                baTemp = &( (ccSpcParam *)target->personality )->temp;
                baTime = &( (ccSpcParam *)target->personality )->time;
            }
            else
            {
                ccASSERT( 0 );
            }
            switch ( ID )
            {
            case 178:
                if ( cp->poison )
                {
                    cp->poison = 0;
                    affect++;
                }
                if ( cp->paralysis )
                {
                    cp->paralysis = 0;
                    affect++;
                }
                if ( cp->speedValue < 1.0f )
                {
                    cp->speed = 0;
                    cp->speedValue = 1.0f;
                    affect++;
                }
                if ( baTemp->battleAbility.pAtk < 0 )
                {
                    baTemp->battleAbility.pAtk = 0;
                    baTime->battleAbility.pAtk = 0;
                    affect++;
                }
                if ( baTemp->battleAbility.pDef < 0 )
                {
                    baTemp->battleAbility.pDef = 0;
                    baTime->battleAbility.pDef = 0;
                    affect++;
                }
                if ( baTemp->battleAbility.pHit < 0 )
                {
                    baTemp->battleAbility.pHit = 0;
                    baTime->battleAbility.pHit = 0;
                    affect++;
                }
                if ( baTemp->attribute.soil < 0 )
                {
                    baTemp->attribute.soil = 0;
                    baTime->attribute.soil = 0;
                    affect++;
                }
                if ( baTemp->attribute.water < 0 )
                {
                    baTemp->attribute.water = 0;
                    baTime->attribute.water = 0;
                    affect++;
                }
                if ( baTemp->attribute.fire < 0 )
                {
                    baTemp->attribute.fire = 0;
                    baTime->attribute.fire = 0;
                    affect++;
                }
                if ( baTemp->attribute.wind < 0 )
                {
                    baTemp->attribute.wind = 0;
                    baTime->attribute.wind = 0;
                    affect++;
                }
                if ( baTemp->attribute.thunder < 0 )
                {
                    baTemp->attribute.thunder = 0;
                    baTime->attribute.thunder = 0;
                    affect++;
                }
                if ( baTemp->attribute.dark < 0 )
                {
                    baTemp->attribute.dark = 0;
                    baTime->attribute.dark = 0;
                    affect++;
                }
                effCure( target );
                if ( affect > 0 )
                {
                    target->EntryAffect( creator, 16, 0, ID, 0 );
                }
                break;
            case 179:
                if ( cp->charm )
                {
                    cp->charm = 0;
                    affect++;
                }
                if ( cp->confusion )
                {
                    cp->confusion = 0;
                    affect++;
                }
                if ( cp->sleep )
                {
                    cp->sleep = 0;
                    affect++;
                }
                if ( cp->curse )
                {
                    cp->curse = 0;
                    affect++;
                }
                if ( baTemp->battleAbility.mAtk < 0 )
                {
                    baTemp->battleAbility.mAtk = 0;
                    baTime->battleAbility.mAtk = 0;
                    affect++;
                }
                if ( baTemp->battleAbility.mDef < 0 )
                {
                    baTemp->battleAbility.mDef = 0;
                    baTime->battleAbility.mDef = 0;
                    affect++;
                }
                if ( baTemp->battleAbility.mHit < 0 )
                {
                    baTemp->battleAbility.mHit = 0;
                    baTime->battleAbility.mHit = 0;
                    affect++;
                }
                effSanity( target );
                if ( affect > 0 )
                {
                    target->EntryAffect( creator, 16, 0, ID, 0 );
                }
                break;
            case 180:
                if ( checkPartyAnnihilation() == 0 )
                {
                    target->HP = target->maxHP;
                    target->SP = 0;
                    effResurrect( target );
                    target->EntryAffect( creator, 20, 0, ID, 0 );
                }
                break;
            }
            if ( creator && ( creator->base->type & 0x5 ) && type == 0 )
            {
                n = creator->GetSP() - ccGetSkillParam( ID )->cost;
                if ( n < 0 )
                {
                    n = 0;
                }
                creator->SP = n;
            }
        }
        if ( creator && ( type == 0 || type == 2 ) && ( creator->base->type & 0x5 ) )
        {
            if ( static_cast<ccSpcChar *>( creator )->anmFlag )
            {
                creator->skillID = 0;
                creator->skillStatus = 0;
                endFlag = 1;
            }
        }
        else
        {
            endFlag = 1;
        }
    }
}
#endif

/*
================
ccSkill::TornadoSystem
================
*/
#ifdef NON_MATCHING // 00577540 TornadoSystem__7ccSkillFv OPEN: 112 of 315 words, register/schedule: retail spills TC1 and BLUR (30 materialized by li each time, unfolded) and keeps TC2..TC9 in s8..s3; the TC1/BLUR initialization form and declaration order are unsettled
void ccSkill::TornadoSystem()
{
    float offset[4];
    int TC9;
    int TC8;
    int TC7;
    int TC6;
    int TC5;
    int TC4;
    int TC3;
    int TC2;
    int TC1;
    int LAG;
    int BLUR;

    BLUR = 30;
    BLUR += 10;
    LAG = 5;
    TC1 = 30;
    TC1 += LAG;
    TC2 = TC1 + LAG;
    TC3 = TC2 + LAG;
    TC4 = TC3 + LAG;
    TC5 = TC4 + LAG;
    TC6 = TC5 + LAG;
    TC7 = TC6 + LAG;
    TC8 = TC7 + LAG;
    TC9 = TC8 + LAG;

    if ( count == 0 )
    {
        switch ( param->type & 0xfc )
        {
        case 4:
            level = ID - 196;
            break;
        case 8:
            level = ID - 208;
            break;
        case 16:
            level = ID - 228;
            break;
        case 32:
            level = ID - 240;
            break;
        case 64:
            level = ID - 260;
            break;
        }
        if ( ccCheckTarget( target ) )
        {
            effMagicAttackSign( target, param->type & 0xfc );
            if ( level >= 3 )
            {
                m_effElm = ccSkillTornadeElementsGenerate( this, level );
            }
        }
        else
        {
            endFlag = 1;
            if ( creator && ( type == 0 || type == 2 ) )
            {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
    }
    if ( m_effElm && level >= 3 )
    {
        if ( m_effElm->m_delFlag )
        {
            m_effElm = 0;
            holdFlag = 0;
            endFlag = 1;
            if ( creator && ( type == 0 || type == 2 ) )
            {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
    }
    else if ( count == 20 )
    {
        ccVu0ClearVector( offset );
        effSkillTornadeSmoke( tPos, offset, param->type & 0xfc, level );
    }
    else if ( count == 30 )
    {
        int sndcode[4] = { 59, 59, 60, 61 };

        ccSeOn3D( sndcode[level - 1], tPos );
        effSkillTornadeRingsPos( tPos, param->type & 0xfc, level );
        if ( creator && ( type == 0 || type == 2 ) )
        {
            creator->skillID = 0;
            creator->skillStatus = 0;
        }
    }
    else if ( count == TC1 || count == TC2 || count == TC3 || count == TC4 || count == TC5 || count == TC6 || count == TC7 || count == TC8 || count == TC9 )
    {
        if ( ccCheckTarget( target ) && target->condition.dead == 0 )
        {
            ccSkillDamage( creator, target, acFlag, ID );
        }
        else
        {
            ccSkillDamage( creator, tPos, tType, ID );
        }
    }
    if ( count == BLUR && checkCameraShakeRange( tPos ) )
    {
        ccMenu->menuNoiz->SetNoizBs( 20 );
        cameraShake( 0, 2, 20, 2 );
    }
    if ( count > TC9 )
    {
        holdFlag = 0;
        endFlag = 1;
    }
}
#endif

/*
================
ccSkill::FallSystem
================
*/
void ccSkill::FallSystem()
{
    int i;
    float f;
    float r;
    float rr;
    float zz;
    int n;
    float p[4];
    int TC3;
    int TC2;
    int LAG;
    int TC1;

    // the debug info records LAG, TC2 and TC3 too; nothing reads them
    LAG = 0;
    TC1 = 20;
    TC2 = 0;
    TC3 = 0;
    if ( count == 0 )
    {
        if ( ccCheckTarget( target ) )
        {
            effMagicAttackSign( target, param->type & 0xfc );
            if ( param->type & 0x10 )
            {
                startParticleEffect( target, 38 );
            }
        }
        else
        {
            endFlag = 1;
        }
        if ( creator && ( type == 0 || type == 2 ) )
        {
            creator->skillID = 0;
            creator->skillStatus = 0;
        }
        switch ( param->type & 0xfc )
        {
        case 4:
            level = ID - 192;
            break;
        case 16:
            level = ID - 224;
            break;
        case 64:
            level = ID - 256;
            break;
        case 128:
            level = ID - 272;
            break;
        }
        tempCnt = FallSystemLevelTbl[level - 1];
    }
    if ( count >= TC1 && step < FallSystemLevelTbl[level - 1] )
    {
        if ( level >= 3 )
        {
            if ( m_effElm == 0 )
            {
                m_effElm = ccFallElementGenerate( this, param->type & 0xfc, level );
                m_effElm->m_skillPtr = this;
            }
        }
        else if ( ( count - TC1 ) % fsDelay[level - 1] == 0 )
        {
            if ( target && ccCheckTarget( target ) )
            {
                sceVu0CopyVector( p, tPos );
                zz = p[2];
                n = rand() >> 3;
                r = target->base->width;
                if ( r < 200.0f )
                {
                    r *= 1.6f;
                }
                rr = r - 0.8f * r * (float)( n % 101 ) / 100.0f;
                f = DEG2RAD( (short)( ( n & 0x3f00 ) - 4096 ) );
                p[2] = rr * sinf( f );
                r = rr * cosf( f );
                f = DEG2RAD( (short)( ( n << 8 ) & 0xff00 ) );
                p[0] = r * sinf( f );
                p[1] = -r * cosf( f );
                p[3] = 1.0f;
                p[2] = p[2] + ( 500.0f + ( zz + target->base->height ) );
                if ( !( p[2] < 900.0f ) )
                {
                    if ( ( worldman->GetFieldType() == 4 && game->dungeon == 0 ) || game->area == 2 )
                    {
                        p[2] = 890.0f;
                    }
                }
                effPtr[effNum] = effMeteoFireBall2( p, target, param->type & 0xfc );
                effNum++;
                step++;
                ccSeOn3D( 57, tPos );
            }
            else
            {
                endFlag = 1;
            }
        }
    }
    if ( level >= 3 )
    {
        if ( m_effElm && m_effElm->m_delFlag )
        {
            m_effElm = 0;
            holdFlag = 0;
            endFlag = 1;
        }
    }
    else if ( count > TC1 )
    {
        for ( i = 0; i < 8; i++ )
        {
            if ( effPtr[i] && effPtr[i]->endFlag )
            {
                effPtr[i] = 0;
                tempCnt--;
                ccSkillDamage2( creator, target, tPos, tType, acFlag, ID );
            }
        }
        if ( tempCnt == 0 && step >= FallSystemLevelTbl[level - 1] )
        {
            holdFlag = 0;
            endFlag = 1;
        }
    }
}

/*
================
ccSkill::ConvergenceSystem
================
*/
void ccSkill::ConvergenceSystem()
{
    int START = 20;
    int MOVE = 45;
    int FIRE = START + 20;
    float tp[4];
    float sp[4];
    int maxFragmentTbl[4] = { 6, 8, 10, 12 };
    int maxSmokeObjTbl[4] = { 6, 8, 10, 12 };
    int maxChargeObjTbl[4] = { 8, 16, 24, 32 };
    if ( count == 0 )
    {
        effPtr[0] = 0;
        if ( ccCheckTarget( target ) )
        {
            effMagicAttackSign( target, param->type & 0xfc );
        }
        else
        {
            endFlag = 1;
            if ( creator && ( type == 0 || type == 2 ) )
            {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
        switch ( param->type & 0xfc )
        {
        case 8:
            level = ID - 212;
            break;
        case 16:
            level = ID - 232;
            break;
        case 32:
            level = ID - 244;
            break;
        case 64:
            level = ID - 264;
            break;
        case 128:
            level = ID - 276;
            break;
        }
    }
    else if ( count == START )
    {
        if ( target && ccCheckTarget( target ) )
        {
            sceVu0CopyVector( tp, target->pos );
            sceVu0CopyVector( tPos, target->pos );
            if ( level >= 3 )
            {
                m_effElm = ccConvergenceElementGenerate( this, param->type & 0xfc, level );
            }
            else
            {
                effPtr[0] = effSkillChargeObject( target, param->type, level );
                ccSeOn3D( 63, tPos );
            }
        }
        else
        {
            endFlag = 1;
            if ( creator && ( type == 0 || type == 2 ) )
            {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
    }
    else if ( count == MOVE )
    {
        if ( level < 3 )
        {
            ccSeOn3D( 64, tPos );
        }
    }
    else if ( count == FIRE )
    {
        atkCnt = 1;
        if ( level < 3 && effPtr[0] )
        {
            effPtr[0]->temp[0].i = 1;
        }
        if ( creator && ( type == 0 || type == 2 ) )
        {
            creator->skillID = 0;
            creator->skillStatus = 0;
        }
    }
    else if ( level >= 3 )
    {
        if ( m_effElm && m_effElm->m_delFlag )
        {
            endFlag = 1;
            if ( ccCheckTarget( target ) )
            {
                ccSkillDamage( creator, target, acFlag, ID );
            }
        }
    }
    else if ( effPtr[0] && effPtr[0]->temp[0].i > 1 )
    {
        if ( tempCnt == 0 )
        {
            if ( tempCnt == 0 && target && ccCheckTarget( target ) )
            {
                sceVu0CopyVector( tp, target->pos );
                tp[2] += 0.5f * target->base->height;
                ccVu0ZeroVector( sp );
                sp[0] = DEG2RAD( -16384 );
                effRadiateSomething( tp, sp, 30.0f, param->type & 0xfc, maxFragmentTbl[level - 1] );
                switch ( param->type & 0xfc )
                {
                case 8:
                    effSmokeIce( tp, sp, 30.0f, 0.5f, maxSmokeObjTbl[level - 1] );
                    break;
                case 16:
                    effSmokeSparks( tp, sp, 30.0f, 2.0f, maxSmokeObjTbl[level - 1] );
                    break;
                case 32:
                    effSmokeLeaf( tp, sp, 30.0f, 1.0f, maxSmokeObjTbl[level - 1] );
                    break;
                case 64:
                    effSmokeElectric( tp, sp, 30.0f, 1.0f, maxSmokeObjTbl[level - 1] );
                    break;
                case 128:
                    effSmokeSmoke( tp, sp, 30.0f, 2.0f, maxSmokeObjTbl[level - 1] );
                    break;
                }
                ccSkillDamage( creator, target, acFlag, ID );
                if ( checkCameraShakeRange( tPos ) )
                {
                    ccMenu->menuNoiz->SetNoizBs( 10 );
                    cameraShake( 0, 2, 10, 0 );
                }
                if ( ( param->type & 0xfc ) == 8 )
                {
                    ccSeOn3DNote( 66, tPos, 52 );
                }
                else
                {
                    effSkillBreakSE( tp, param->type & 0xfc );
                }
            }
            tempCnt = maxChargeObjTbl[level - 1] + 1;
        }
        if ( effPtr[0] && effPtr[0]->temp[0].i >= tempCnt )
        {
            holdFlag = 0;
            endFlag = 1;
        }
    }
}

/*
================
ccSkill::UpheavalSystem
================
*/
#ifdef NON_MATCHING // 005787c0 UpheavalSystem__7ccSkillFv OPEN: 499 of 528 words (the diff is the same operations shifted), register/schedule: retail builds TE as daddiu 4, addu TS, addiu 30 and compares count against TC1 + 14 and TC2 + 14 with a li 14 + addu where the compiler emits addiu; same unfolded-constant shape as TornadoSystem
void ccSkill::UpheavalSystem()
{
    int s;
    int TE;
    int TS;
    int TC4;
    int TC3;
    int TC2;
    int TC1;
    int START;

    START = 20;
    TC1 = START + 15;
    TC2 = TC1 + 20;
    TC3 = TC2 + 20;
    TC4 = TC3 + 20;
    TS = 2;
    TE = 4 + TS + 30;
    s = 0;
    if ( count == 0 )
    {
        if ( target && ccCheckTarget( target ) )
        {
            effMagicAttackSign( target, param->type & 0xfc );
        }
        else
        {
            endFlag = 1;
            if ( creator && ( type == 0 || type == 2 ) )
            {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
        switch ( param->type & 0xfc )
        {
        case 4:
            level = ID - 200;
            break;
        case 8:
            level = ID - 216;
            break;
        case 32:
            level = ID - 248;
            break;
        case 128:
            level = ID - 280;
            break;
        }
    }
    else if ( count == START )
    {
        int s1;
        ccParticleGenerator *gp;
        float pp[4];

        switch ( param->type & 0xfc )
        {
        case 4:
            s1 = 144;
            break;
        case 8:
            s1 = 145;
            break;
        case 32:
            s1 = 144;
            break;
        case 128:
            s1 = 146;
            break;
        }
        if ( level >= 3 )
        {
            m_effElm = ccUpheavalElementGenerate( this, level );
        }
        gp = new ccParticleGenerator( &particleGeneratorTbl[s1], 0, 0, 0, 0 );
        ccVu0ZeroVector( pp );
        pp[2] = 40.0f;
        sceVu0CopyVector( gp->offset, pp );
        sceVu0CopyVector( gp->pos, tPos );
        startParticleGenerator( gp );
    }
    if ( level > 0 )
    {
        if ( count == TC1 || count == TC1 + TS || count == TC1 + TS + TS || count == TC1 + TS + TS + TS )
        {
            s = ( count - TC1 ) / 2 + 1;
        }
    }
    if ( level > 1 )
    {
        if ( count == TC2 || count == TC2 + TS || count == TC2 + TS + TS || count == TC2 + TS + TS + TS )
        {
            s = ( count - TC2 ) / 2 + 5;
        }
    }
    if ( level > 2 )
    {
        if ( count == TC3 || count == TC3 + TS || count == TC3 + TS + TS || count == TC3 + TS + TS + TS )
        {
            s = ( count - TC3 ) / 2 + 9;
        }
    }
    if ( level > 3 )
    {
        if ( count == TC4 || count == TC4 + TS || count == TC4 + TS + TS || count == TC4 + TS + TS + TS )
        {
            s = ( count - TC4 ) / 2 + 13;
        }
    }
    if ( level < 3 && s )
    {
        short pillarDegTbl[16] = { 0, -32768, 16384, -16384, 24576, -8192, 8192, -24576, -16384, 16384, 0, -32768, 8192, -24576, 24576, -8192 };
        float rr[4];
        float pp[4];
        float r;
        float d;
        int p;
        ccEffect *eff;
        int sc;

        switch ( param->type & 0xfc )
        {
        case 4:
            sc = s % 4;
            p = sc + 29;
            break;
        case 8:
            sc = s % 4;
            p = sc + 33;
            break;
        case 32:
            sc = s % 4;
            p = sc + 37;
            break;
        case 128:
            p = 41;
            break;
        }
        eff = ccNewEffect( p );
        if ( eff )
        {
            eff->lifeTime = 80;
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
            sceVu0CopyVector( pp, tPos );
            pp[0] += r * cosf( d );
            pp[1] += r * sinf( d );
            sceVu0CopyVector( eff->offset, pp );
            ccVu0ZeroVector( rr );
            rr[2] = DEG2RAD( (short)( RAD2DEG( d ) + 32767 + 16385 ) );
            sceVu0CopyVector( eff->rot, rr );
            ( (ccClump *)eff->effPtr )->SetFogSw( 1 );
        }
    }
    if ( ( level < 3 && count == TC1 + 14 ) || ( level == 2 && count == TC2 + 14 ) )
    {
        int dmg;

        dmg = ccSkillDamage2( creator, target, tPos, tType, acFlag, ID );
        ccSeOn3DNote( 56, tPos, 67 );
        if ( checkCameraShakeRange( tPos ) )
        {
            cameraShake( 0, 2, 10, 0 );
        }
    }
    if ( count == TC1 && creator && ( type == 0 || type == 2 ) )
    {
        creator->skillID = 0;
        creator->skillStatus = 0;
    }
    if ( ( level == 1 && count == TC1 + TE ) || ( level == 2 && count == TC2 + TE ) || ( level >= 3 && m_effElm && m_effElm->m_delFlag ) )
    {
        holdFlag = 0;
        endFlag = 1;
    }
}
#endif

/*
================
ccSkill::SummonsSystem
================
*/
#ifdef NON_MATCHING // 00579000 SummonsSystem__7ccSkillFv OPEN: 129 of 465 words, register/schedule: opcodes identical, retail colors this s0, DAMAGE s1, END s2, s/sp s3; ours rotates this to s3 (declaration orders tried)
void ccSkill::SummonsSystem()
{
    int START;
    int DAMAGE;
    int END;
    int sp;
    int FREE;
    float vp[4];
    int s;

    DAMAGE = 52;
    END = 62;
    s = 0;
    FREE = 150;
    START = 30;
    if ( ID == 289 )
    {
        DAMAGE = FREE;
        END = 190;
    }
    if ( ID == 290 )
    {
        DAMAGE = 115;
        END = 125;
    }
    if ( count == 0 )
    {
        if ( target && ccCheckTarget( target ) )
        {
            ccSeOn3D( 62, tPos );
            effMagicAttackSign( target, param->type & 0xfc );
        }
        else
        {
            endFlag = 1;
            if ( creator && ( type == 0 || type == 2 ) )
            {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
        switch ( param->type & 0xfc )
        {
        case 4:
            level = ID - 204;
            break;
        case 8:
            level = ID - 220;
            break;
        case 16:
            level = ID - 236;
            break;
        case 32:
            level = ID - 252;
            break;
        case 64:
            level = ID - 268;
            break;
        case 128:
            level = ID - 284;
            break;
        default:
            if ( ID > 290 )
            {
                level = ID - 290;
            }
            else
            {
                level = 1;
            }
            break;
        }
    }
    else if ( count == START )
    {
        ccSeOn3D( 62, tPos );
        if ( ID == 289 )
        {
            s = 1;
        }
        if ( ID == 290 )
        {
            s = 2;
            sceVu0CopyVector( vp, tPos );
            if ( ccCheckTarget( target ) )
            {
                vp[2] += 0.5f * target->base->height;
            }
            effSBLockon( vp );
        }
        effSummonsRing( cPos, param->type & 0xfc, level, s );
        effSummonsElement( cPos, cHeight, cDirc[2], param->type & 0xfc, s );
        if ( ID == 289 )
        {
            s = 0;
            if ( ccCheckTarget( target ) )
            {
                switch ( ccCheckObjectSize( target ) )
                {
                case 4:
                    s = 0;
                    break;
                case 3:
                    s = 1;
                    break;
                case 1:
                    s = 2;
                    break;
                }
            }
            effTCDrillMissile( cPos, tPos, s );
        }
        if ( level >= 3 && ID != 289 && ID != 290 )
        {
            m_effElm = ccSummonsElementGenerate( this, param->type & 0xfc, level );
        }
    }
    sp = ID;
    if ( sp != 289 && sp != 290 )
    {
        if ( count == DAMAGE )
        {
            ccSeOn3D( 35, cPos );
            switch ( param->type & 0xfc )
            {
            case 4:
                ccSeOn3D( 56, cPos );
                break;
            case 8:
                ccSeOn3DNote( 66, cPos, 48 );
                break;
            case 128:
                ccSeOn3D( 69, cPos );
                break;
            }
        }
        if ( level >= 3 )
        {
            if ( m_effElm && m_effElm->m_delFlag )
            {
                holdFlag = 0;
                if ( ccCheckTarget( creator ) && ( type == 0 || type == 2 ) )
                {
                    creator->skillID = 0;
                    creator->skillStatus = 0;
                }
                endFlag = 1;
            }
        }
        else
        {
            if ( count == DAMAGE )
            {
                ccSkillDamage2( creator, target, tPos, tType, acFlag, ID );
                if ( checkCameraShakeRange( cPos ) )
                {
                    if ( level == 1 )
                    {
                        cameraShake( 0, 2, 20, 0 );
                    }
                    else
                    {
                        cameraShake( 2, 2, 30, 2 );
                    }
                    ccMenu->menuNoiz->SetNoizBs( 20 );
                }
            }
            if ( count == END )
            {
                holdFlag = 0;
                endFlag = 1;
                if ( ccCheckTarget( creator ) && ( type == 0 || type == 2 ) )
                {
                    creator->skillID = 0;
                    creator->skillStatus = 0;
                }
            }
        }
    }
    else
    {
        if ( count == DAMAGE )
        {
            ccSkillDamage2( creator, target, tPos, tType, acFlag, sp );
        }
        if ( count == END )
        {
            holdFlag = 0;
            endFlag = 1;
            if ( ccCheckTarget( creator ) && ( type == 0 || type == 2 ) )
            {
                creator->skillID = 0;
                creator->skillStatus = 0;
            }
        }
    }
}
#endif

/*
================
ccCheckTargetConditionBySkill
================
*/
int ccCheckTargetConditionBySkill( ccChar *tp, int sid )
{
    ccBattleAbility *ba;
    ccAttribute *at;
    ccCondition *cd;

    cd = &tp->condition;
    if ( tp->base->type & 0x60 )
    {
        ba = &( (ccEnemyParam *)tp->personality )->temp.battleAbility;
        at = &( (ccEnemyParam *)tp->personality )->temp.attribute;
    }
    else if ( tp->base->type & 0x80 )
    {
        ba = &( (ccBossParam *)tp->personality )->temp.battleAbility;
        at = &( (ccBossParam *)tp->personality )->temp.attribute;
    }
    else if ( tp->base->type & 0x4 )
    {
        ba = &( (ccSpcParam *)tp->personality )->temp.battleAbility;
        at = &( (ccSpcParam *)tp->personality )->temp.attribute;
    }
    else
    {
        return -1;
    }
    switch ( sid )
    {
    case 156:
        if ( cd->poison > 0 )
        {
            return cd->poison;
        }
        break;
    case 157:
        if ( cd->paralysis > 0 )
        {
            return cd->paralysis;
        }
        break;
    case 158:
        if ( cd->speedValue > 0.0f )
        {
            return cd->speed;
        }
        break;
    case 159:
        if ( cd->charm > 0 )
        {
            return cd->charm;
        }
        break;
    case 160:
        if ( cd->sleep > 0 )
        {
            return cd->sleep;
        }
        break;
    case 161:
        if ( cd->confusion > 0 )
        {
            return cd->confusion;
        }
        break;
    case 162:
        if ( cd->curse > 0 )
        {
            return cd->curse;
        }
        break;
    case 163:
        if ( ba->pAtk < 0 )
        {
            return ba->pAtk;
        }
        break;
    case 164:
        if ( ba->pDef < 0 )
        {
            return ba->pDef;
        }
        break;
    case 165:
        if ( ba->pHit < 0 )
        {
            return ba->pHit;
        }
        break;
    case 166:
        if ( ba->mAtk < 0 )
        {
            return ba->mAtk;
        }
        break;
    case 167:
        if ( ba->mDef < 0 )
        {
            return ba->mDef;
        }
        break;
    case 168:
        if ( ba->mHit < 0 )
        {
            return ba->mHit;
        }
        break;
    case 169:
        if ( at->soil < 0 )
        {
            return at->soil;
        }
        break;
    case 170:
        if ( at->water < 0 )
        {
            return at->water;
        }
        break;
    case 171:
        if ( at->fire < 0 )
        {
            return at->fire;
        }
        break;
    case 172:
        if ( at->wind < 0 )
        {
            return at->wind;
        }
        break;
    case 173:
        if ( at->thunder < 0 )
        {
            return at->thunder;
        }
        break;
    case 174:
        if ( at->dark < 0 )
        {
            return at->dark;
        }
        break;
    case 175:
        return cd->regeneHP;
    case 176:
        return cd->regeneSP;
    case 177:
        if ( cd->speedValue > 1.0f )
        {
            return cd->speed;
        }
        break;
    case 181:
        if ( ba->pAtk > 0 )
        {
            return ba->pAtk;
        }
        break;
    case 182:
        if ( ba->pDef > 0 )
        {
            return ba->pDef;
        }
        break;
    case 183:
        if ( ba->pHit > 0 )
        {
            return ba->pHit;
        }
        break;
    case 184:
        if ( ba->mAtk > 0 )
        {
            return ba->mAtk;
        }
        break;
    case 185:
        if ( ba->mDef > 0 )
        {
            return ba->mDef;
        }
        break;
    case 186:
        if ( ba->mHit > 0 )
        {
            return ba->mHit;
        }
        break;
    case 187:
        if ( at->soil > 0 )
        {
            return at->soil;
        }
        break;
    case 188:
        if ( at->water > 0 )
        {
            return at->water;
        }
        break;
    case 189:
        if ( at->fire > 0 )
        {
            return at->fire;
        }
        break;
    case 190:
        if ( at->wind > 0 )
        {
            return at->wind;
        }
        break;
    case 191:
        if ( at->thunder > 0 )
        {
            return at->thunder;
        }
        break;
    case 192:
        if ( at->dark > 0 )
        {
            return at->dark;
        }
        break;
    }
    return 0;
}


// common.cpp -- the character parameter tables, the condition and attribute helpers, and the battle damage and level-up code of ccChar

#include "source/common.h"
#include "source/LvUpPar.h"
#include "source/enemy.h"
#include "source/particle.h"
#include "source/boss02.h"
#include "source/spc.h"
#include "source/personal.h"
#include "source/gamectrl.h"
#include "source/party.h"
#include <stdlib.h>
#include <math.h>
#include "source/effect.h"
#include "source/calc.h"
#include "source/world_man.h"
#include "source/camera.h"
#include "system/sysdrawenv.h"
#include "source/menu.h"

/*
================
ccChar::ccChar
================
*/
ccChar::ccChar()
{
    cmndLink = 0;
    cmndSort = 0;
    affectFunc = 0;
    affectPerson = 0;
    affectType = 0;
    affectColorFix = 0;
    affectColorRate = 0;
    affectParam[0] = 0;
    affectParam[1] = 0;
    affectParam[2] = 0;
    affectHoldNest = 0;
    affectMask = 0;
    ccsc = 0;
    clump = 0;
    anm = 0;
    base = 0;
    personality = 0;
    ClearCondition();
    condition.dead = 0;
    conditionEffect = 0;
    conditionNum = -1;
    targetChar = 0;
    skillID = 0;
    skillStatus = -1;
    hitAttribute = 0;
    transparency = 1.0f;
    setTransparency = 1.0f;
    transDist = 1;
}

/*
================
ccChar::~ccChar
================
*/
ccChar::~ccChar()
{
    ccDeleteCmnd( this );
    if ( conditionEffect )
    {
        delete conditionEffect;
    }
}

/*
================
ccChar::EntryAffect
================
*/
void ccChar::EntryAffect( ccChar *ch, short t, short p0, short p1, short p2 )
{
    if ( ccCheckTarget( this ) != 0 )
    {
        if ( ( base->type & 0xe0 ) && affectType == 13 )
        {
            return;
        }
        if ( t == 5 )
        {
            condition.hold = 1;
        }
        else if ( t != 6 && affectFunc )
        {
            affectPerson = ch;
            affectType = t;
            affectParam[0] = p0;
            affectParam[1] = p1;
            affectParam[2] = p2;
            affectColor = 0;
            switch ( t )
            {
            case 1:
            case 2:
            case 3:
            case 4:
                affectColorCnt = -10;
                affectColorRate = 70;
                affectColor = 255;
                break;
            case 7:
            case 8:
            case 9:
            case 10:
                affectColorCnt = -5;
                affectColorRate = 65;
                affectColor = 0xd0ff60;
                break;
            }
            if ( affectColor )
            {
                conditionColor = 0;
                conditionColorRate = 0;
                conditionColorCnt = 12;
            }
            if ( ( affectMask & ( 1 << t ) ) == 0 )
            {
                affectFunc( this );
            }
        }
    }
}

/*
================
ccChar::Draw
================
*/
int ccChar::Draw()
{
    float amb[4];
    float ambs[4];
    float limit = 0.0f;
    int near;
    short conCol = 0;
    float rate;
    int result;

    result = 0;
    worldman->SetActiveLayer( 5 );
    if ( condition.dead != 0 && condition.dead != 1 )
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
            ccDrawEnv::active->SetFogBlend( 60.0f, 0 );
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
            if ( conditionNum != -1 && ccSpcConditionEffectSW() )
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
    if ( transDist == 0 || checkCameraType() == 1 )
    {
        near = 1;
    }
    if ( game->area == 0 )
    {
        rate = ccGetCameraTransparency( pos, base->width, base->height, 4000.0f, 400.0f, near );
    }
    else
    {
        rate = ccGetCameraTransparency( pos, base->width, base->height, 7000.0f, 600.0f, near );
    }
    transparency = setTransparency * rate;
    if ( near )
    {
        ccDrawEnv::active->SetShadowAlpha( setTransparency );
    }
    else
    {
        ccDrawEnv::active->SetShadowAlpha( transparency );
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
        result = 1;
    }
    ccDrawEnv::active->SetShadowAlpha( 1.0f );
    ccDrawEnv::active->ResetFogBlend();
    worldman->SetActiveLayer( 0 );
    return result;
}

/*
================
ccChar::SetBaseParam
================
*/
void ccChar::SetBaseParam( ccSpcParam *b )
{
    base = &b->base;
    personality = b;
    b->real = b->elm;
    ccClearParamElement( &b->tune );
    ccClearParamElement( &b->temp );
    ccClearParamElement( &b->time );
    maxHP = b->maxHP;
    maxSP = b->maxSP;
    HP = maxHP;
    SP = maxSP;
    ClearCondition();
    condition.dead = 0;
}

/*
================
ccChar::SetBaseParam
================
*/
void ccChar::SetBaseParam( ccEnemyParamData *d, ccEnemyParam *b )
{
    base = &d->base;
    personality = b;
    b->real = d->elm;
    ccClearParamElement( &b->temp );
    ccClearParamElement( &b->time );
    maxHP = d->maxHP;
    maxSP = d->maxSP;
    HP = maxHP;
    SP = maxSP;
    b->PP = 0;
    b->PPcount = 0;
    ClearCondition();
    condition.dead = 0;
}

/*
================
ccChar::SetBaseParam
================
*/
void ccChar::SetBaseParam( ccNpcParam *b )
{
    base = &b->base;
    ClearCondition();
    condition.dead = 0;
}

/*
================
ccChar::SetBaseParam
================
*/
void ccChar::SetBaseParam( ccGimmickParam *b )
{
    base = &b->base;
    ClearCondition();
    condition.dead = 0;
}

/*
================
ccChar::SetBaseParam
================
*/
void ccChar::SetBaseParam( ccBossParamData *d, ccBossParam *b )
{
    base = &d->base;
    personality = b;
    b->real = d->elm;
    ccClearParamElement( &b->temp );
    ccClearParamElement( &b->time );
    maxHP = d->maxHP;
    maxSP = d->maxSP;
    HP = maxHP;
    SP = maxSP;
    b->PP = 0;
    b->PPcount = 0;
    b->PPrestore = 0;
    ClearCondition();
    condition.dead = 0;
}

/*
================
ccChar::CalcReal
================
*/
void ccChar::CalcReal( int flag )
{
    int siz;
    ccBossParamData *dt;
    ccBossParam *b;
    ccCharParamElement *tune;
    ccCharParamElement *elm;
    ccCharParamElement *real;
    ccEquipmentParam *eq;

    if ( base->type & 0x7 )
    {
        ccSpcParam *b;

        b = (ccSpcParam *)personality;
        // the debug info records elm and real as locals; nothing else reads them
        elm = &b->elm;
        real = &b->real;
        tune = &b->tune;
        b->real = b->elm;
        eq = &equipmentHeadTbl[b->equipment.head];
        *tune = eq->elm;
        eq = &equipmentBodyTbl[b->equipment.body];
        ccAddParamElement( tune, &eq->elm, 999, -999 );
        eq = &equipmentLegTbl[b->equipment.leg];
        ccAddParamElement( tune, &eq->elm, 999, -999 );
        eq = &equipmentArmTbl[b->equipment.arm];
        ccAddParamElement( tune, &eq->elm, 999, -999 );
        eq = ccGetJobWeaponParam( b->job, b->equipment.weapon );
        ccAddParamElement( tune, &eq->elm, 999, -999 );
        ccAddParamElement( &b->real, &b->tune, 999, -999 );
        maxHP = b->maxHP;
        maxSP = b->maxSP;
        if ( flag == 0 )
        {
            ConditionTimeCount();
        }
        ConditionBattleEffect();
        ccAddParamElement( &b->real, &b->temp, 999, -999 );
    }
    else if ( base->type & 0x60 )
    {
        ccEnemyParamData *dt;
        ccEnemyParam *b;

        dt = ccGetEnemyParam( base->id );
        b = (ccEnemyParam *)personality;
        b->real = dt->elm;
        maxHP = dt->maxHP;
        maxSP = dt->maxSP;
        if ( flag == 0 )
        {
            ConditionTimeCount();
        }
        ConditionBattleEffect();
        ccAddParamElement( &b->real, &b->temp, 32767, 0 );
        if ( flag == 0 && b->PPcount != 0 )
        {
            b->PPcount--;
            if ( b->PPcount <= 0 )
            {
                b->PPcount = 0;
                b->PP = dt->maxPP / 2;
                effProtect( this, 1, -1 );
                ccMenu->SetProtect( 1, this );
            }
        }
    }
    else if ( base->type & 0x80 )
    {
        dt = ccGetBossParam( base->id );
        b = (ccBossParam *)personality;
        b->real = dt->elm;
        if ( flag == 0 )
        {
            ConditionTimeCount();
        }
        ConditionBattleEffect();
        ccAddParamElement( &b->real, &b->temp, 32767, 0 );
        if ( flag == 0 && b->PPcount != 0 && b->PP >= 0 )
        {
            b->PPcount--;
            if ( b->PPcount <= 0 )
            {
                b->PPcount = 0;
                b->PPrestore++;
                if ( b->PPrestore >= 2 )
                {
                    b->PPrestore = 2;
                    b->PP = dt->maxPP * 3 / 4;
                }
                else
                {
                    b->PP = dt->maxPP / 2;
                }
                siz = 2;
                if ( base->id == 0 )
                {
                    siz = 1;
                }
                effProtect( this, 1, siz );
                ccMenu->SetProtect( 1, this );
            }
        }
    }
    if ( flag <= 0 && game->area != 0 )
    {
        DispConditionEffect();
    }
}

/*
================
ccChar::ConditionTimeCount
================
*/
void ccChar::ConditionTimeCount()
{
    int sv;
    ccBossParam *b;
    int t;
    ccCharParamElement *temp;
    ccCharParamElement *time;

    t = base->type & 0x7;
    if ( t )
    {
        ccSpcParam *b;

        b = (ccSpcParam *)personality;
        temp = &b->temp;
        time = &b->time;
    }
    else if ( base->type & 0x60 )
    {
        ccEnemyParam *b;

        b = (ccEnemyParam *)personality;
        temp = &b->temp;
        time = &b->time;
    }
    else if ( base->type & 0x80 )
    {
        b = (ccBossParam *)personality;
        temp = &b->temp;
        time = &b->time;
    }
    else
    {
        return;
    }
    if ( time->battleAbility.pAtk > 0 )
    {
        if ( --time->battleAbility.pAtk == 0 )
        {
            temp->battleAbility.pAtk = 0;
        }
    }
    else if ( time->battleAbility.pAtk < 0 )
    {
        time->battleAbility.pAtk = 0;
        temp->battleAbility.pAtk = 0;
    }
    if ( time->battleAbility.pDef > 0 )
    {
        if ( --time->battleAbility.pDef == 0 )
        {
            temp->battleAbility.pDef = 0;
        }
    }
    else if ( time->battleAbility.pDef < 0 )
    {
        time->battleAbility.pDef = 0;
        temp->battleAbility.pDef = 0;
    }
    if ( time->battleAbility.pHit > 0 )
    {
        if ( --time->battleAbility.pHit == 0 )
        {
            temp->battleAbility.pHit = 0;
        }
    }
    else if ( time->battleAbility.pHit < 0 )
    {
        time->battleAbility.pHit = 0;
        temp->battleAbility.pHit = 0;
    }
    if ( time->battleAbility.mAtk > 0 )
    {
        if ( --time->battleAbility.mAtk == 0 )
        {
            temp->battleAbility.mAtk = 0;
        }
    }
    else if ( time->battleAbility.mAtk < 0 )
    {
        time->battleAbility.mAtk = 0;
        temp->battleAbility.mAtk = 0;
    }
    if ( time->battleAbility.mDef > 0 )
    {
        if ( --time->battleAbility.mDef == 0 )
        {
            temp->battleAbility.mDef = 0;
        }
    }
    else if ( time->battleAbility.mDef < 0 )
    {
        time->battleAbility.mDef = 0;
        temp->battleAbility.mDef = 0;
    }
    if ( time->battleAbility.mHit > 0 )
    {
        if ( --time->battleAbility.mHit == 0 )
        {
            temp->battleAbility.mHit = 0;
        }
    }
    else if ( time->battleAbility.mHit < 0 )
    {
        time->battleAbility.mHit = 0;
        temp->battleAbility.mHit = 0;
    }
    if ( time->attribute.soil > 0 )
    {
        if ( --time->attribute.soil == 0 )
        {
            temp->attribute.soil = 0;
        }
    }
    else if ( time->attribute.soil < 0 )
    {
        time->attribute.soil = 0;
        temp->attribute.soil = 0;
    }
    if ( time->attribute.water > 0 )
    {
        if ( --time->attribute.water == 0 )
        {
            temp->attribute.water = 0;
        }
    }
    else if ( time->attribute.water < 0 )
    {
        time->attribute.water = 0;
        temp->attribute.water = 0;
    }
    if ( time->attribute.fire > 0 )
    {
        if ( --time->attribute.fire == 0 )
        {
            temp->attribute.fire = 0;
        }
    }
    else if ( time->attribute.fire < 0 )
    {
        time->attribute.fire = 0;
        temp->attribute.fire = 0;
    }
    if ( time->attribute.wind > 0 )
    {
        if ( --time->attribute.wind == 0 )
        {
            temp->attribute.wind = 0;
        }
    }
    else if ( time->attribute.wind < 0 )
    {
        time->attribute.wind = 0;
        temp->attribute.wind = 0;
    }
    if ( time->attribute.thunder > 0 )
    {
        if ( --time->attribute.thunder == 0 )
        {
            temp->attribute.thunder = 0;
        }
    }
    else if ( time->attribute.thunder < 0 )
    {
        time->attribute.thunder = 0;
        temp->attribute.thunder = 0;
    }
    if ( time->attribute.dark > 0 )
    {
        if ( --time->attribute.dark == 0 )
        {
            temp->attribute.dark = 0;
        }
    }
    else if ( time->attribute.dark < 0 )
    {
        time->attribute.dark = 0;
        temp->attribute.dark = 0;
    }
    if ( condition.sleep > 0 )
    {
        condition.sleep--;
    }
    else if ( condition.sleep < 0 )
    {
        condition.sleep = 0;
    }
    if ( condition.confusion > 0 )
    {
        condition.confusion--;
    }
    else if ( condition.confusion < 0 )
    {
        condition.confusion = 0;
    }
    if ( condition.charm > 0 )
    {
        condition.charm--;
    }
    else if ( condition.charm < 0 )
    {
        condition.charm = 0;
    }
    if ( condition.paralysis > 0 )
    {
        condition.paralysis--;
    }
    else if ( condition.paralysis < 0 )
    {
        condition.paralysis = 0;
    }
    if ( condition.speed > 0 )
    {
        if ( --condition.speed == 0 )
        {
            condition.speedValue = 1.0f;
        }
    }
    else if ( condition.speed < 0 )
    {
        condition.speed = 0;
        condition.speedValue = 1.0f;
    }
    if ( condition.regeneHP != 0 )
    {
        condition.regeneHP--;
        if ( condition.regeneHP % 60 == 0 )
        {
            sv = maxHP / 50;
            if ( sv == 0 )
            {
                sv = 1;
            }
            EntryAffect( this, 9, sv, 0, 0 );
        }
    }
    if ( condition.poison != 0 && ccMenu != 0 )
    {
        if ( ccMenu->CheckMenuType() == -1 )
        {
            condition.poison--;
            if ( condition.poison % 90 == 0 )
            {
                sv = 0;
                if ( t )
                {
                    ccSpcChar *spc;

                    spc = (ccSpcChar *)this;
                    if ( spc->noDeathFlag )
                    {
                        // a no-death party member takes no poison damage
                        sv = -1;
                    }
                }
                if ( sv == 0 )
                {
                    sv = maxHP / 100;
                    if ( sv == 0 )
                    {
                        sv = 1;
                    }
                    EntryAffect( this, 3, sv, 0, 0 );
                }
            }
        }
    }
    if ( condition.curse == 0 )
    {
        if ( t )
        {
            ccSpcChar *spc;

            spc = (ccSpcChar *)this;
            if ( spc->CheckSpRegeneSpeed() )
            {
                if ( game->inBattle )
                {
                    if ( ccSys->count % 60 == 0 )
                    {
                        sv = maxSP / 50;
                        if ( sv == 0 )
                        {
                            sv = 1;
                        }
                        SP += sv;
                    }
                }
                else
                {
                    if ( ccSys->count % 60 == 0 )
                    {
                        sv = maxSP / 20;
                        if ( sv == 0 )
                        {
                            sv = 1;
                        }
                        SP += sv;
                    }
                }
            }
            else
            {
                if ( game->inBattle )
                {
                    if ( ccSys->count % 60 == 0 )
                    {
                        sv = maxSP / 100;
                        if ( sv == 0 )
                        {
                            sv = 1;
                        }
                        SP += sv;
                    }
                }
                else
                {
                    if ( ccSys->count % 60 == 0 )
                    {
                        sv = maxSP / 33;
                        if ( sv == 0 )
                        {
                            sv = 1;
                        }
                        SP += sv;
                    }
                }
            }
            if ( SP > maxSP )
            {
                SP = maxSP;
            }
        }
        else
        {
            if ( ccSys->count % 60 == 0 )
            {
                sv = maxSP / 50;
                if ( sv == 0 )
                {
                    sv = 1;
                }
                SP += sv;
                if ( SP > maxSP )
                {
                    SP = maxSP;
                }
            }
        }
    }
    if ( condition.regeneSP != 0 )
    {
        condition.regeneSP--;
        if ( condition.regeneSP % 60 == 0 )
        {
            sv = maxSP / 50;
            if ( sv == 0 )
            {
                sv = 1;
            }
            EntryAffect( this, 10, sv, 0, 0 );
        }
    }
    if ( condition.curse != 0 )
    {
        condition.curse--;
        if ( condition.curse % 90 == 0 )
        {
            sv = maxSP / 100;
            if ( sv == 0 )
            {
                sv = 1;
            }
            EntryAffect( this, 4, sv, 0, 0 );
        }
    }
}

/*
================
ccChar::ConditionBattleEffect
================
*/
void ccChar::ConditionBattleEffect()
{
    ccEquipment *eq;
    ccEquipmentParam *eqp;
    int t;

    condition.drainHP = 0;
    condition.drainSP = 0;
    condition.critical = 0;
    condition.dying = 0;
    condition.invincible = 0;
    if ( base->type & 0x7 )
    {
        eq = &( (ccSpcParam *)personality )->equipment;
        eqp = ccGetEquipHeadParam( eq->head );
        ccSetBeffToCondition( &condition, &eqp->beff );
        eqp = ccGetEquipBodyParam( eq->body );
        ccSetBeffToCondition( &condition, &eqp->beff );
        eqp = ccGetEquipArmParam( eq->arm );
        ccSetBeffToCondition( &condition, &eqp->beff );
        eqp = ccGetEquipLegParam( eq->leg );
        ccSetBeffToCondition( &condition, &eqp->beff );
        t = ( (ccSpcParam *)personality )->job;
        switch ( t )
        {
        case 0:
            eqp = ccGetEquipWeapon1Param( eq->weapon );
            break;
        case 1:
            eqp = ccGetEquipWeapon2Param( eq->weapon );
            break;
        case 2:
            eqp = ccGetEquipWeapon3Param( eq->weapon );
            break;
        case 3:
            eqp = ccGetEquipWeapon4Param( eq->weapon );
            break;
        case 4:
            eqp = ccGetEquipWeapon5Param( eq->weapon );
            break;
        case 5:
            eqp = ccGetEquipWeapon6Param( eq->weapon );
            break;
        }
        ccSetBeffToCondition( &condition, &eqp->beff );
    }
    else if ( base->type & 0x60 )
    {
        ccEnemyParamData *dt;

        dt = ccGetEnemyParam( base->id );
        ccSetBeffToCondition( &condition, &dt->beff );
    }
    else if ( base->type & 0x80 )
    {
        ccBossParamData *dt;

        dt = ccGetBossParam( base->id );
        ccSetBeffToCondition( &condition, &dt->beff );
    }
}

/*
================
ccChar::ClearCondition
================
*/
void ccChar::ClearCondition()
{
    condition.curse = 0;
    condition.sleep = 0;
    condition.confusion = 0;
    condition.charm = 0;
    condition.poison = 0;
    condition.paralysis = 0;
    condition.regeneHP = 0;
    condition.regeneSP = 0;
    condition.speed = 0;
    condition.speedValue = 1.0f;
    condition.hold = 0;
    condition.drainHP = 0;
    condition.drainSP = 0;
    condition.critical = 0;
    condition.dying = 0;
    condition.invincible = 0;
}

/*
================
ccChar::ClearCondition
================
*/
void ccChar::ClearCondition( ccSpcParam *sp )
{
    ClearCondition();
    ccClearParamElement( &sp->temp );
    ccClearParamElement( &sp->time );
}

/*
================
ccChar::ClearCondition
================
*/
void ccChar::ClearCondition( ccEnemyParam *ep )
{
    ClearCondition();
    ccClearParamElement( &ep->temp );
    ccClearParamElement( &ep->time );
    ep->PP = 0;
    ep->PPcount = 0;
}

static ccStoreCondition storeCondition[18];

/*
================
ccStoreSpcCondition
================
*/
void ccStoreSpcCondition()
{
    ccChar *ch;
    int id;
    int i;

    for ( i = 0; i < 18; i++ )
    {
        id = ccSpcManager.CheckSpc( i );
        if ( id >= 0 )
        {
            ch = ccSpcManager.registry[id].charPtr;
            if ( ch )
            {
                ccStoreSpcConditionOne( ch );
            }
        }
    }
}

/*
================
ccStoreSpcConditionOne
================
*/
void ccStoreSpcConditionOne( ccChar *ch )
{
    int i;
    ccSpcParam *param;
    ccStoreCondition *con;

    con = storeCondition;
    param = (ccSpcParam *)ch->personality;
    i = ch->base->id;
    con[i].condition = ch->condition;
    storeCondition[i].temp = param->temp;
    storeCondition[i].time = param->time;
    storeCondition[i].HP = ch->HP;
    storeCondition[i].SP = ch->SP;
    storeCondition[i].maxHP = ch->maxHP;
    storeCondition[i].maxSP = ch->maxSP;
    storeCondition[i].conditionNum = ch->conditionNum;
}

// invented helper (name not recorded): reads the field through the game pointer it is
// handed, as retail does after the area test
static inline int ccGameField( ccGame *g )
{
    return g->field;
}

/*
================
ccRestoreSpcCondition
================
*/
void ccRestoreSpcCondition( ccChar *ch )
{
    ccSpcParam *param;
    ccStoreCondition *con;
    int i;

    if ( !( game->area == 1 && ccGameField( game ) == 13 && saveData->eventStatus[39] == 1 )
        && game->area != 0 && game->areaPrev != -1 )
    {
        con = storeCondition;
        i = ch->base->id;
        param = (ccSpcParam *)ch->personality;
        ch->condition = con[i].condition;
        param->temp = storeCondition[i].temp;
        param->time = storeCondition[i].time;
        ch->HP = storeCondition[i].HP;
        ch->SP = storeCondition[i].SP;
        ch->maxHP = storeCondition[i].maxHP;
        ch->maxSP = storeCondition[i].maxSP;
        ch->conditionNum = storeCondition[i].conditionNum;
    }
}

/*
================
ccClearSpcCondition
================
*/
void ccClearSpcCondition()
{
    int i;
    int df;
    ccSpcChar *ch;
    ccCondition *con;
    int id;

    ccSpcConditionEffectOFF();
    for ( i = 0; i < 18; i++ )
    {
        id = ccSpcManager.CheckSpc( i );
        if ( id >= 0 )
        {
            ch = ccSpcManager.registry[id].charPtr;
            if ( ch )
            {
                con = &ch->condition;
                df = con->dead;
                ch->ManualModeAI( 1 );
                ch->ai->SetRemoteCmd( 0 );
                ch->noDeathFlag = 1;
                ccDeleteCmnd( ch );
                ch->ClearCondition( (ccSpcParam *)ch->personality );
                con->dead = df;
            }
        }
    }
}

/*
================
ccChar::CheckLevelUp
================
*/
int ccChar::CheckLevelUp()
{
    int c;
    ccLevelUpTbl *tbl;
    ccSpcParam *p;
    ccCharParamElement *elm;

    c = 0;
    tbl = &LevelUpParamTbl[base->id];
    p = (ccSpcParam *)personality;
    elm = &p->elm;
    // the bytes need the subtraction spelling (a plain "> 999" compiles to slti)
    while ( base->exp - 999 > 0 )
    {
        base->exp -= 1000;
        base->level++;
        ccAddBattleAbility( &elm->battleAbility, &tbl->battleAbility, 999, 0 );
        ccAddAttribute( &elm->attribute, &tbl->attribute, 999, 0 );
        ccAddTolerance( &elm->tolerance, &tbl->tolerance, 999, 0 );
        p->maxHP += tbl->maxHP;
        p->maxSP += tbl->maxSP;
        if ( p->maxHP < 1 )
        {
            p->maxHP = 1;
        }
        if ( p->maxHP > 9999 )
        {
            p->maxHP = 9999;
        }
        if ( p->maxSP < 1 )
        {
            p->maxSP = 1;
        }
        if ( p->maxSP > 999 )
        {
            p->maxSP = 999;
        }
        maxHP = p->maxHP;
        maxSP = p->maxSP;
        HP += tbl->maxHP;
        SP += tbl->maxSP;
        if ( HP > 9999 )
        {
            HP = 9999;
        }
        if ( SP > 999 )
        {
            SP = 999;
        }
        c++;
        if ( base->level >= 99 )
        {
            base->level = 99;
            base->exp = 0;
            break;
        }
    }
    return c;
}

/*
================
ccChar::LevelDown
================
*/
void ccChar::LevelDown()
{
    ccTolerance tol;
    ccAttribute atr;
    ccBattleAbility ba;
    ccLevelUpTbl *tbl;
    ccSpcParam *p;
    ccCharParamElement *elm;

    base->level--;
    if ( base->level <= 0 )
    {
        base->level = 1;
        return;
    }
    tbl = &LevelUpParamTbl[base->id];
    p = (ccSpcParam *)personality;
    elm = &p->elm;
    ba.pAtk = -tbl->battleAbility.pAtk;
    ba.pDef = -tbl->battleAbility.pDef;
    ba.pHit = -tbl->battleAbility.pHit;
    ba.pEva = -tbl->battleAbility.pEva;
    ba.mAtk = -tbl->battleAbility.mAtk;
    ba.mDef = -tbl->battleAbility.mDef;
    ba.mHit = -tbl->battleAbility.mHit;
    ba.mEva = -tbl->battleAbility.mEva;
    ccAddBattleAbility( &elm->battleAbility, &ba, 999, 0 );
    atr.soil = -tbl->attribute.soil;
    atr.water = -tbl->attribute.water;
    atr.fire = -tbl->attribute.fire;
    atr.wind = -tbl->attribute.wind;
    atr.thunder = -tbl->attribute.thunder;
    atr.dark = -tbl->attribute.dark;
    ccAddAttribute( &elm->attribute, &atr, 999, 0 );
    tol.spirit = -tbl->tolerance.spirit;
    tol.body = -tbl->tolerance.body;
    ccAddTolerance( &elm->tolerance, &tol, 999, 0 );
    p->maxHP -= tbl->maxHP;
    p->maxSP -= tbl->maxSP;
    if ( p->maxHP < 1 )
    {
        p->maxHP = 1;
    }
    if ( p->maxHP > 9999 )
    {
        p->maxHP = 9999;
    }
    if ( p->maxSP < 1 )
    {
        p->maxSP = 1;
    }
    if ( p->maxSP > 999 )
    {
        p->maxSP = 999;
    }
    maxHP = p->maxHP;
    maxSP = p->maxSP;
    if ( HP > p->maxHP )
    {
        HP = p->maxHP;
    }
    if ( SP > p->maxSP )
    {
        SP = p->maxSP;
    }
}

/*
================
ccChar::CalcBattleDamage
================
*/
int ccChar::CalcBattleDamage( ccChar *t, int s, float mag, int h )
{
    return CalcBattleDamage( t, ccGetSkillParam( s ), mag, h );
}

/*
================
ccChar::CalcBattleDamage
================
*/
#ifdef NON_MATCHING // 0056d910 CalcBattleDamage__6ccCharFP6ccCharP12ccSkillParamfi OPEN: 1626 of 2064 words, register/schedule: retail sign-extends the short attribute sums (dsll32/dsra32, 12 sites), orders the first two sh stores differently, places the 10000 clamp later and assigns other spill slots
int ccChar::CalcBattleDamage( ccChar *t, ccSkillParam *sk, float mag, int h )
{
    int dmg;
    int pdmg;
    int hit;
    int rec;
    int rectemp;
    ccAttribute *sat;
    int charType;
    ccBattleAbility *bbt;
    ccAttribute *bat;
    ccBattleAbility bbtd;
    ccAttribute batd;
    int npd;
    ccSpcChar *spc;
    ccBattleAbility *tbt;
    ccBattleAbility *tbtElm;
    ccAttribute *tat;
    ccAttribute *tatElm;
    int adef;
    int d0;
    int d1;
    int asodmg;
    int awadmg;
    int afidmg;
    int awidmg;
    int athdmg;
    int adadmg;
    int siz;
    int dsp;
    int dhp;
    int hp;
    ccEnemy *en;
    ccCondition *con;

    if ( ccCheckTarget( this ) == 0 )
    {
        return -1;
    }
    if ( condition.dead != 0 && condition.dead != 1 )
    {
        return -1;
    }
    if ( ccCheckTarget( t ) == 0 )
    {
        return -1;
    }
    if ( t->condition.dead != 0 )
    {
        return -1;
    }
    dmg = -1;
    hit = h;
    if ( h < 0 )
    {
        hit = rand() % 101;
    }
    else if ( h == 0 )
    {
        hit = 100;
    }
    else
    {
        h = -1;
    }
    rec = 0;
    sat = &sk->attribute;
    charType = base->type;
    if ( charType & 0x7 )
    {
        ccSpcParam *b;

        b = (ccSpcParam *)personality;
        bbt = &b->real.battleAbility;
        bat = &b->real.attribute;
    }
    else if ( charType & 0x60 )
    {
        ccEnemyParam *b;

        b = (ccEnemyParam *)personality;
        bbt = &b->real.battleAbility;
        bat = &b->real.attribute;
    }
    else if ( charType & 0x80 )
    {
        ccBossParam *b;

        b = (ccBossParam *)personality;
        bbt = &b->real.battleAbility;
        bat = &b->real.attribute;
    }
    else
    {
        bbt = &bbtd;
        bat = &batd;
        bbtd.pAtk = 0;
        bbtd.pDef = 0;
        bbtd.pHit = 999;
        bbtd.pEva = 0;
        bbtd.mAtk = 0;
        bbtd.mDef = 0;
        bbtd.mHit = 999;
        bbtd.mEva = 0;
        batd.soil = 0;
        batd.water = 0;
        batd.fire = 0;
        batd.wind = 0;
        batd.thunder = 0;
        batd.dark = 0;
        hit = 100;
    }
    npd = 0;
    if ( charType & 0x7 )
    {
        spc = (ccSpcChar *)this;
        if ( spc->noDeathFlag )
        {
            npd = 1;
        }
    }
    if ( ccMenu->forbid )
    {
        npd = 1;
    }
    charType = t->base->type;
    tbtElm = 0;
    tatElm = 0;
    adef = 0;
    if ( charType & 0x7 )
    {
        ccSpcParam *b;

        b = (ccSpcParam *)t->personality;
        tbt = &b->real.battleAbility;
        tat = &b->real.attribute;
    }
    else if ( charType & 0x60 )
    {
        tbt = &( (ccEnemyParam *)t->personality )->real.battleAbility;
        tbtElm = &ccGetEnemyParam( t->base->id )->elm.battleAbility;
        tat = &( (ccEnemyParam *)t->personality )->real.attribute;
        tatElm = &ccGetEnemyParam( t->base->id )->elm.attribute;
        adef = ccGetEnemyParam( t->base->id )->Exdefense;
    }
    else if ( charType & 0x80 )
    {
        tbt = &( (ccBossParam *)t->personality )->real.battleAbility;
        tbtElm = &ccGetBossParam( t->base->id )->elm.battleAbility;
        tat = &( (ccBossParam *)t->personality )->real.attribute;
        tatElm = &ccGetBossParam( t->base->id )->elm.attribute;
        adef = ccGetBossParam( t->base->id )->Exdefense;
    }
    else
    {
        return -1;
    }
    if ( !( adef != 0 && (
        ( adef & 0x1 ) && ( sk->type & 0x1 ) && tbt->pDef >= tbtElm->pDef ||
        ( adef & 0x2 ) && ( sk->type & 0x2 ) && tbt->mDef >= tbtElm->mDef ||
        ( adef & 0x4 ) && ( sk->type & 0x4 ) && tat->soil >= tatElm->soil ||
        ( adef & 0x8 ) && ( sk->type & 0x8 ) && tat->water >= tatElm->water ||
        ( adef & 0x10 ) && ( sk->type & 0x10 ) && tat->fire >= tatElm->fire ||
        ( adef & 0x20 ) && ( sk->type & 0x20 ) && tat->wind >= tatElm->wind ||
        ( adef & 0x40 ) && ( sk->type & 0x40 ) && tat->thunder >= tatElm->thunder ||
        ( adef & 0x80 ) && ( sk->type & 0x80 ) && tat->dark >= tatElm->dark ) ) )
    {
        adef = 0;
    }
    asodmg = 0;
    awadmg = 0;
    afidmg = 0;
    awidmg = 0;
    athdmg = 0;
    adadmg = 0;
    if ( sk->type & 1 )
    {
        if ( hit < 5 )
        {
            dmg = -1;
        }
        else if ( hit >= 95 )
        {
            dmg = 1;
            hit = 100;
        }
        else
        {
            hit += ( bbt->pHit + sk->hit - tbt->pEva * 2 / 3 ) / 5;
            if ( hit < 50 )
            {
                dmg = -1;
                if ( hit < 0 )
                {
                    hit = 0;
                }
            }
            else
            {
                dmg = 1;
                if ( hit > 100 )
                {
                    hit = 100;
                }
            }
        }
        if ( dmg > 0 )
        {
            if ( ( adef & 0xfd ) == 0 )
            {
                d0 = bbt->pAtk + sk->atk;
                d1 = tbt->pDef;
                if ( d0 <= 0 )
                {
                    d0 = 1;
                }
                if ( d1 <= 0 )
                {
                    d1 = 1;
                }
                dmg = d0 * d0 / ( d1 * 2 );
                dmg = dmg * hit / 100;
                if ( dmg <= 0 )
                {
                    dmg = 1;
                }
                if ( sk->type & 0x4 )
                {
                    d0 = sat->soil;
                    if ( d0 != 0 )
                    {
                        d0 = ( d0 + bat->soil ) / 5;
                        d1 = tat->soil / 5;
                        if ( d0 <= 0 )
                        {
                            d0 = 1;
                        }
                        if ( d1 <= 0 )
                        {
                            d1 = 1;
                        }
                        asodmg = d0 * d0 / ( d1 * 2 );
                    }
                    if ( asodmg < 0 )
                    {
                        asodmg = 0;
                    }
                    else if ( tat->soil >= 999 )
                    {
                        rectemp = asodmg / 5;
                        if ( rectemp <= 0 )
                        {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if ( sk->type & 0x8 )
                {
                    if ( sat->water != 0 )
                    {
                        d0 = ( sat->water + bat->water ) / 5;
                        d1 = tat->water / 5;
                        if ( d0 <= 0 )
                        {
                            d0 = 1;
                        }
                        if ( d1 <= 0 )
                        {
                            d1 = 1;
                        }
                        awadmg = d0 * d0 / ( d1 * 2 );
                    }
                    if ( awadmg < 0 )
                    {
                        awadmg = 0;
                    }
                    else if ( tat->water >= 999 )
                    {
                        rectemp = awadmg / 5;
                        if ( rectemp <= 0 )
                        {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if ( sk->type & 0x10 )
                {
                    if ( sat->fire != 0 )
                    {
                        d0 = ( sat->fire + bat->fire ) / 5;
                        d1 = tat->fire / 5;
                        if ( d0 <= 0 )
                        {
                            d0 = 1;
                        }
                        if ( d1 <= 0 )
                        {
                            d1 = 1;
                        }
                        afidmg = d0 * d0 / ( d1 * 2 );
                    }
                    if ( afidmg < 0 )
                    {
                        afidmg = 0;
                    }
                    else if ( tat->fire >= 999 )
                    {
                        rectemp = afidmg / 5;
                        if ( rectemp <= 0 )
                        {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if ( sk->type & 0x20 )
                {
                    if ( sat->wind != 0 )
                    {
                        d0 = ( sat->wind + bat->wind ) / 5;
                        d1 = tat->wind / 5;
                        if ( d0 <= 0 )
                        {
                            d0 = 1;
                        }
                        if ( d1 <= 0 )
                        {
                            d1 = 1;
                        }
                        awidmg = d0 * d0 / ( d1 * 2 );
                    }
                    if ( awidmg < 0 )
                    {
                        awidmg = 0;
                    }
                    else if ( tat->wind >= 999 )
                    {
                        rectemp = awidmg / 5;
                        if ( rectemp <= 0 )
                        {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if ( sk->type & 0x40 )
                {
                    if ( sat->thunder != 0 )
                    {
                        d0 = ( sat->thunder + bat->thunder ) / 5;
                        d1 = tat->thunder / 5;
                        if ( d0 <= 0 )
                        {
                            d0 = 1;
                        }
                        if ( d1 <= 0 )
                        {
                            d1 = 1;
                        }
                        athdmg = d0 * d0 / ( d1 * 2 );
                    }
                    if ( athdmg < 0 )
                    {
                        athdmg = 0;
                    }
                    else if ( tat->thunder >= 999 )
                    {
                        rectemp = athdmg / 5;
                        if ( rectemp <= 0 )
                        {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if ( sk->type & 0x80 )
                {
                    if ( sat->dark != 0 )
                    {
                        d0 = ( sat->dark + bat->dark ) / 5;
                        d1 = tat->dark / 5;
                        if ( d0 <= 0 )
                        {
                            d0 = 1;
                        }
                        if ( d1 <= 0 )
                        {
                            d1 = 1;
                        }
                        adadmg = d0 * d0 / ( d1 * 2 );
                    }
                    if ( adadmg < 0 )
                    {
                        adadmg = 0;
                    }
                    else if ( tat->dark >= 999 )
                    {
                        rectemp = adadmg / 5;
                        if ( rectemp <= 0 )
                        {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                dmg += asodmg + awadmg + afidmg + awidmg + athdmg + adadmg;
                dmg = dmg * sk->dmgRate / 100;
                dmg = (int)( dmg * mag );
                if ( dmg >= 10000 )
                {
                    dmg = 9999;
                }
            }
            else
            {
                if ( h < 0 && ( adef & ~0xfc ) == 0 )
                {
                    ccParticleAttributeGuard( t, this );
                }
                dmg = 0;
            }
            if ( h < 0 && saveData->plcol != 0 && ( adef & 0xfd ) == 0 )
            {
                if ( charType & 0x60 )
                {
                    if ( !ccCheckDrainEnemy( t->base->id ) )
                    {
                        ccEnemyParam *ep;
                        ccEnemyParamData *epd;

                        ep = (ccEnemyParam *)t->personality;
                        epd = ccGetEnemyParam( t->base->id );
                        if ( ep->PPcount == 0 && ep->PP >= 0 && epd->maxPP >= 0 && npd == 0 )
                        {
                            if ( adef == 0 )
                            {
                                d0 = bbt->pAtk + sk->atk;
                                d1 = epd->pDefPP;
                                if ( d0 <= 0 )
                                {
                                    d0 = 1;
                                }
                                if ( d1 <= 0 )
                                {
                                    d1 = 1;
                                }
                                pdmg = d0 * d0 / ( d1 * 2 );
                                pdmg = pdmg * hit / 100;
                                if ( pdmg <= 0 )
                                {
                                    pdmg = 1;
                                }
                                pdmg += asodmg + awadmg + afidmg + awidmg + athdmg + adadmg;
                                pdmg = pdmg * sk->dmgRate / 100;
                                pdmg = (int)( pdmg * mag );
                                if ( pdmg >= 10000 )
                                {
                                    pdmg = 9999;
                                }
                            }
                            else
                            {
                                pdmg = 0;
                            }
                            ep->PP += pdmg;
                            if ( ep->PP >= epd->maxPP )
                            {
                                ep->PP = epd->maxPP;
                                if ( t->HP - dmg > 0 )
                                {
                                    ep->PPcount = 300;
                                    ep->PP = 0;
                                    effProtect( t, 0, -1 );
                                    ccMenu->SetProtect( 0, t );
                                }
                            }
                        }
                    }
                }
                else if ( charType & 0x80 )
                {
                    ccBossParam *ep;
                    ccBossParamData *epd;

                    ep = (ccBossParam *)t->personality;
                    epd = ccGetBossParam( t->base->id );
                    if ( ep->PPcount == 0 && ep->PP >= 0 && epd->maxPP >= 0 && ep->PPcount == 0 && ep->PP >= 0 && epd->maxPP >= 0 && npd == 0 )
                    {
                        if ( adef == 0 )
                        {
                            d0 = bbt->pAtk + sk->atk;
                            d1 = epd->pDefPP;
                            if ( d0 <= 0 )
                            {
                                d0 = 1;
                            }
                            if ( d1 <= 0 )
                            {
                                d1 = 1;
                            }
                            pdmg = d0 * d0 / ( d1 * 2 );
                            pdmg = pdmg * hit / 80;
                            if ( pdmg <= 0 )
                            {
                                pdmg = 1;
                            }
                            pdmg += asodmg + awadmg + afidmg + awidmg + athdmg + adadmg;
                            pdmg = pdmg * sk->dmgRate / 100;
                            if ( pdmg >= 10000 )
                            {
                                pdmg = 9999;
                            }
                            pdmg = (int)( pdmg * mag );
                        }
                        else
                        {
                            pdmg = 0;
                        }
                        ep->PP += pdmg;
                        if ( ep->PP >= epd->maxPP )
                        {
                            ep->PPcount = 300;
                            ep->PP = 0;
                            siz = 2;
                            if ( base->id == 0 )
                            {
                                siz = 1;
                            }
                            effProtect( t, 0, siz );
                            ccMenu->SetProtect( 0, t );
                        }
                    }
                }
            }
            if ( h < 0 && sk->cost == 0 && ( adef & 0xfd ) == 0 )
            {
                con = &condition;
                if ( condition.critical != 0 )
                {
                    if ( rand() % 100 <= con->critical )
                    {
                        dmg += dmg;
                        ccParticleCritical( t );
                    }
                }
                if ( con->dying != 0 && !( charType & 0x80 ) )
                {
                    en = (ccEnemy *)t;
                    if ( en->entParam.entRoot != 0 )
                    {
                        if ( rand() % 100 <= con->dying )
                        {
                            hp = t->HP * 3 / 4;
                            if ( dmg < hp )
                            {
                                dmg = hp;
                                ccParticleDying( t );
                            }
                        }
                    }
                }
                if ( con->drainHP != 0 )
                {
                    if ( rand() % 100 <= con->drainHP )
                    {
                        dhp = ( dmg + 1 ) / 2;
                        if ( t->HP < dmg )
                        {
                            dhp = ( t->HP + 1 ) / 2;
                        }
                        EntryAffect( t, 9, dhp, 0, 0 );
                        effDrainCtrl( this, t, 0, 5, 5 );
                    }
                }
                if ( con->drainSP != 0 )
                {
                    if ( rand() % 100 <= con->drainSP )
                    {
                        dsp = ( dmg + 1 ) / 2;
                        if ( t->HP < dmg )
                        {
                            dsp = ( t->HP + 1 ) / 2;
                        }
                        if ( t->SP < dsp )
                        {
                            dsp = t->SP;
                        }
                        EntryAffect( t, 10, dsp, 0, 0 );
                        t->EntryAffect( this, 4, dsp, 0, 0 );
                        effDrainCtrl( this, t, 1, 5, 5 );
                    }
                }
                if ( t->condition.invincible != 0 )
                {
                    if ( rand() % 100 <= con->invincible )
                    {
                        dmg = 0;
                        ccParticleNoDamage( t );
                    }
                }
            }
        }
    }
    else if ( sk->type & 2 )
    {
        if ( hit < 5 )
        {
            dmg = -1;
        }
        else if ( hit >= 95 )
        {
            dmg = 1;
            hit = 100;
        }
        else
        {
            hit += ( bbt->mHit + sk->hit - tbt->mEva * 2 / 3 ) / 5;
            if ( hit < 50 )
            {
                dmg = -1;
                if ( hit < 0 )
                {
                    hit = 0;
                }
            }
            else
            {
                dmg = 1;
                if ( hit > 100 )
                {
                    hit = 100;
                }
            }
        }
        if ( dmg > 0 )
        {
            if ( ( adef & 0xfe ) == 0 )
            {
                d0 = bbt->mAtk + sk->atk;
                d1 = tbt->mDef;
                if ( d0 <= 0 )
                {
                    d0 = 1;
                }
                if ( d1 <= 0 )
                {
                    d1 = 1;
                }
                dmg = d0 * d0 / ( d1 * 2 );
                dmg = dmg * hit / 100;
                if ( dmg <= 0 )
                {
                    dmg = 1;
                }
                if ( sk->type & 0x4 )
                {
                    if ( sat->soil != 0 )
                    {
                        d0 = ( sat->soil + bat->soil ) / 5;
                        d1 = tat->soil / 5;
                        if ( d0 <= 0 )
                        {
                            d0 = 1;
                        }
                        if ( d1 <= 0 )
                        {
                            d1 = 1;
                        }
                        asodmg = d0 * d0 / ( d1 * 2 );
                    }
                    if ( asodmg < 0 )
                    {
                        asodmg = 0;
                    }
                    else if ( tat->soil >= 999 )
                    {
                        rectemp = asodmg / 5;
                        if ( rectemp <= 0 )
                        {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if ( sk->type & 0x8 )
                {
                    if ( sat->water != 0 )
                    {
                        d0 = ( sat->water + bat->water ) / 5;
                        d1 = tat->water / 5;
                        if ( d0 <= 0 )
                        {
                            d0 = 1;
                        }
                        if ( d1 <= 0 )
                        {
                            d1 = 1;
                        }
                        awadmg = d0 * d0 / ( d1 * 2 );
                    }
                    if ( awadmg < 0 )
                    {
                        awadmg = 0;
                    }
                    else if ( tat->water >= 999 )
                    {
                        rectemp = awadmg / 5;
                        if ( rectemp <= 0 )
                        {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if ( sk->type & 0x10 )
                {
                    if ( sat->fire != 0 )
                    {
                        d0 = ( sat->fire + bat->fire ) / 5;
                        d1 = tat->fire / 5;
                        if ( d0 <= 0 )
                        {
                            d0 = 1;
                        }
                        if ( d1 <= 0 )
                        {
                            d1 = 1;
                        }
                        afidmg = d0 * d0 / ( d1 * 2 );
                    }
                    if ( afidmg < 0 )
                    {
                        afidmg = 0;
                    }
                    else if ( tat->fire >= 999 )
                    {
                        rectemp = afidmg / 5;
                        if ( rectemp <= 0 )
                        {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if ( sk->type & 0x20 )
                {
                    if ( sat->wind != 0 )
                    {
                        d0 = ( sat->wind + bat->wind ) / 5;
                        d1 = tat->wind / 5;
                        if ( d0 <= 0 )
                        {
                            d0 = 1;
                        }
                        if ( d1 <= 0 )
                        {
                            d1 = 1;
                        }
                        awidmg = d0 * d0 / ( d1 * 2 );
                    }
                    if ( awidmg < 0 )
                    {
                        awidmg = 0;
                    }
                    else if ( tat->wind >= 999 )
                    {
                        rectemp = awidmg / 5;
                        if ( rectemp <= 0 )
                        {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if ( sk->type & 0x40 )
                {
                    if ( sat->thunder != 0 )
                    {
                        d0 = ( sat->thunder + bat->thunder ) / 5;
                        d1 = tat->thunder / 5;
                        if ( d0 <= 0 )
                        {
                            d0 = 1;
                        }
                        if ( d1 <= 0 )
                        {
                            d1 = 1;
                        }
                        athdmg = d0 * d0 / ( d1 * 2 );
                    }
                    if ( athdmg < 0 )
                    {
                        athdmg = 0;
                    }
                    else if ( tat->thunder >= 999 )
                    {
                        rectemp = athdmg / 5;
                        if ( rectemp <= 0 )
                        {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                if ( sk->type & 0x80 )
                {
                    if ( sat->dark != 0 )
                    {
                        d0 = ( sat->dark + bat->dark ) / 5;
                        d1 = tat->dark / 5;
                        if ( d0 <= 0 )
                        {
                            d0 = 1;
                        }
                        if ( d1 <= 0 )
                        {
                            d1 = 1;
                        }
                        adadmg = d0 * d0 / ( d1 * 2 );
                    }
                    if ( adadmg < 0 )
                    {
                        adadmg = 0;
                    }
                    else if ( tat->dark >= 999 )
                    {
                        rectemp = adadmg / 5;
                        if ( rectemp <= 0 )
                        {
                            rectemp = 1;
                        }
                        rec += rectemp;
                    }
                }
                dmg += asodmg + awadmg + afidmg + awidmg + athdmg + adadmg;
                dmg = dmg * sk->dmgRate / 100;
                dmg = (int)( dmg * mag );
                if ( dmg >= 10000 )
                {
                    dmg = 9999;
                }
            }
            else
            {
                if ( h < 0 && ( adef & ~0xfc ) == 0 )
                {
                    ccParticleAttributeGuard( t, this );
                }
                dmg = 0;
            }
            if ( h < 0 && saveData->plcol != 0 && ( adef & 0xfe ) == 0 )
            {
                if ( charType & 0x60 )
                {
                    if ( !ccCheckDrainEnemy( t->base->id ) )
                    {
                        ccEnemyParam *ep;
                        ccEnemyParamData *epd;

                        ep = (ccEnemyParam *)t->personality;
                        epd = ccGetEnemyParam( t->base->id );
                        if ( ep->PPcount == 0 && ep->PP >= 0 && epd->maxPP >= 0 && npd == 0 )
                        {
                            if ( adef == 0 )
                            {
                                d0 = bbt->mAtk + sk->atk;
                                d1 = epd->mDefPP;
                                if ( d0 <= 0 )
                                {
                                    d0 = 1;
                                }
                                if ( d1 <= 0 )
                                {
                                    d1 = 1;
                                }
                                pdmg = d0 * d0 / ( d1 * 2 );
                                pdmg = pdmg * hit / 100;
                                if ( pdmg <= 0 )
                                {
                                    pdmg = 1;
                                }
                                pdmg += asodmg + awadmg + afidmg + awidmg + athdmg + adadmg;
                                pdmg = pdmg * sk->dmgRate / 100;
                                pdmg = (int)( pdmg * mag );
                                if ( pdmg >= 10000 )
                                {
                                    pdmg = 9999;
                                }
                            }
                            else
                            {
                                pdmg = 0;
                            }
                            ep->PP += pdmg;
                            if ( ep->PP >= epd->maxPP )
                            {
                                ep->PP = epd->maxPP;
                                if ( t->HP - dmg > 0 )
                                {
                                    ep->PPcount = 300;
                                    ep->PP = 0;
                                    effProtect( t, 0, -1 );
                                    ccMenu->SetProtect( 0, t );
                                }
                            }
                        }
                    }
                }
                else if ( charType & 0x80 )
                {
                    ccBossParam *ep;
                    ccBossParamData *epd;

                    ep = (ccBossParam *)t->personality;
                    epd = ccGetBossParam( t->base->id );
                    if ( ep->PPcount == 0 && ep->PP >= 0 && epd->maxPP >= 0 && npd == 0 )
                    {
                        if ( adef == 0 )
                        {
                            d0 = bbt->mAtk + sk->atk;
                            d1 = epd->mDefPP;
                            if ( d0 <= 0 )
                            {
                                d0 = 1;
                            }
                            if ( d1 <= 0 )
                            {
                                d1 = 1;
                            }
                            pdmg = d0 * d0 / ( d1 * 2 );
                            pdmg = pdmg * hit / 80;
                            if ( pdmg <= 0 )
                            {
                                pdmg = 1;
                            }
                            pdmg += asodmg + awadmg + afidmg + awidmg + athdmg + adadmg;
                            pdmg = pdmg * sk->dmgRate / 100;
                            if ( pdmg >= 10000 )
                            {
                                pdmg = 9999;
                            }
                            pdmg = (int)( pdmg * mag );
                        }
                        else
                        {
                            pdmg = 0;
                        }
                        ep->PP += pdmg;
                        if ( ep->PP >= epd->maxPP )
                        {
                            ep->PPcount = 300;
                            ep->PP = 0;
                            siz = 2;
                            if ( base->id == 0 )
                            {
                                siz = 1;
                            }
                            effProtect( t, 0, siz );
                            ccMenu->SetProtect( 0, t );
                        }
                    }
                }
            }
        }
    }
    if ( h < 0 && rec > 0 )
    {
        ccEntryRecoveryReq( t, rec );
    }
    return dmg;
}
#endif

/*
================
ccChar::DispConditionEffect
================
*/
void ccChar::DispConditionEffect()
{
    ccBossParam *enemyP;
    ccSpcParam *spcP;
    int selectEffect;
    ccConditionEffect *cep;
    ccCharParamElement *temp;
    ccCharParamElement *time;

    selectEffect = -1;
    cep = (ccConditionEffect *)conditionEffect;
    if ( condition.dead != 0 && condition.dead != 1 )
    {
        if ( cep )
        {
            killConditionEffect( cep );
            conditionEffect = 0;
            conditionNum = -1;
        }
        return;
    }
    if ( base->type & 0x4 )
    {
        if ( ccSpcConditionEffectSW() == 0 || ( base->id == 0 && checkCameraType() == 1 ) )
        {
            if ( cep )
            {
                deleteConditionEffect( cep );
                conditionEffect = 0;
                conditionNum = -1;
            }
            return;
        }
    }
    if ( condition.paralysis )
    {
        if ( conditionNum == 1 )
        {
            goto keep;
        }
        if ( selectEffect == -1 )
        {
            selectEffect = 1;
        }
    }
    if ( condition.sleep )
    {
        if ( conditionNum == 5 )
        {
            goto keep;
        }
        if ( selectEffect == -1 )
        {
            selectEffect = 5;
        }
    }
    if ( condition.confusion )
    {
        if ( conditionNum == 4 )
        {
            goto keep;
        }
        if ( selectEffect == -1 )
        {
            selectEffect = 4;
        }
    }
    if ( condition.charm )
    {
        if ( conditionNum == 3 )
        {
            goto keep;
        }
        if ( selectEffect == -1 )
        {
            selectEffect = 3;
        }
    }
    if ( condition.speed )
    {
        if ( condition.speedValue > 1.0f )
        {
            if ( conditionNum == 22 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 22;
            }
        }
        if ( condition.speedValue < 1.0f )
        {
            if ( conditionNum == 2 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 2;
            }
        }
    }
    if ( base->type & 0x7 )
    {
        spcP = (ccSpcParam *)personality;
        temp = &spcP->temp;
        time = &spcP->time;
    }
    else if ( base->type & 0x60 )
    {
        ccEnemyParam *enemyP;

        enemyP = (ccEnemyParam *)personality;
        temp = &enemyP->temp;
        time = &enemyP->time;
    }
    else if ( base->type & 0x80 )
    {
        enemyP = (ccBossParam *)personality;
        temp = &enemyP->temp;
        time = &enemyP->time;
    }
    if ( time->battleAbility.pAtk )
    {
        if ( temp->battleAbility.pAtk > 0 )
        {
            if ( conditionNum == 23 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 23;
            }
        }
        if ( temp->battleAbility.pAtk < 0 )
        {
            if ( conditionNum == 7 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 7;
            }
        }
    }
    if ( time->battleAbility.pDef )
    {
        if ( temp->battleAbility.pDef > 0 )
        {
            if ( conditionNum == 24 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 24;
            }
        }
        if ( temp->battleAbility.pDef < 0 )
        {
            if ( conditionNum == 8 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 8;
            }
        }
    }
    if ( time->battleAbility.pHit )
    {
        if ( temp->battleAbility.pHit > 0 )
        {
            if ( conditionNum == 25 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 25;
            }
        }
        if ( temp->battleAbility.pHit < 0 )
        {
            if ( conditionNum == 9 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 9;
            }
        }
    }
    if ( time->battleAbility.mAtk )
    {
        if ( temp->battleAbility.mAtk > 0 )
        {
            if ( conditionNum == 26 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 26;
            }
        }
        if ( temp->battleAbility.mAtk < 0 )
        {
            if ( conditionNum == 10 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 10;
            }
        }
    }
    if ( time->battleAbility.mDef )
    {
        if ( temp->battleAbility.mDef > 0 )
        {
            if ( conditionNum == 27 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 27;
            }
        }
        if ( temp->battleAbility.mDef < 0 )
        {
            if ( conditionNum == 11 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 11;
            }
        }
    }
    if ( time->battleAbility.mHit )
    {
        if ( temp->battleAbility.mHit > 0 )
        {
            if ( conditionNum == 28 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 28;
            }
        }
        if ( temp->battleAbility.mHit < 0 )
        {
            if ( conditionNum == 12 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 12;
            }
        }
    }
    if ( time->attribute.soil )
    {
        if ( temp->attribute.soil > 0 )
        {
            if ( conditionNum == 29 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 29;
            }
        }
        if ( temp->attribute.soil < 0 )
        {
            if ( conditionNum == 13 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 13;
            }
        }
    }
    if ( time->attribute.water )
    {
        if ( temp->attribute.water > 0 )
        {
            if ( conditionNum == 30 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 30;
            }
        }
        if ( temp->attribute.water < 0 )
        {
            if ( conditionNum == 14 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 14;
            }
        }
    }
    if ( time->attribute.fire )
    {
        if ( temp->attribute.fire > 0 )
        {
            if ( conditionNum == 31 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 31;
            }
        }
        if ( temp->attribute.fire < 0 )
        {
            if ( conditionNum == 15 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 15;
            }
        }
    }
    if ( time->attribute.wind )
    {
        if ( temp->attribute.wind > 0 )
        {
            if ( conditionNum == 32 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 32;
            }
        }
        if ( temp->attribute.wind < 0 )
        {
            if ( conditionNum == 16 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 16;
            }
        }
    }
    if ( time->attribute.thunder )
    {
        if ( temp->attribute.thunder > 0 )
        {
            if ( conditionNum == 33 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 33;
            }
        }
        if ( temp->attribute.thunder < 0 )
        {
            if ( conditionNum == 17 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 17;
            }
        }
    }
    if ( time->attribute.dark )
    {
        if ( temp->attribute.dark > 0 )
        {
            if ( conditionNum == 34 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 34;
            }
        }
        if ( temp->attribute.dark < 0 )
        {
            if ( conditionNum == 18 )
            {
                goto keep;
            }
            if ( selectEffect == -1 )
            {
                selectEffect = 18;
            }
        }
    }
    if ( condition.regeneHP )
    {
        if ( conditionNum == 20 )
        {
            goto keep;
        }
        if ( selectEffect == -1 )
        {
            selectEffect = 20;
        }
    }
    if ( condition.regeneSP )
    {
        if ( conditionNum == 21 )
        {
            goto keep;
        }
        if ( selectEffect == -1 )
        {
            selectEffect = 21;
        }
    }
    if ( condition.poison )
    {
        if ( conditionNum == 0 )
        {
            goto keep;
        }
        if ( selectEffect == -1 )
        {
            selectEffect = 0;
        }
    }
    if ( condition.curse )
    {
        if ( conditionNum == 6 )
        {
            goto keep;
        }
        if ( selectEffect == -1 )
        {
            selectEffect = 6;
        }
    }
    if ( conditionNum != -1 )
    {
        killConditionEffect( cep );
        conditionEffect = 0;
        conditionNum = -1;
    }
    if ( selectEffect == -1 )
    {
        return;
    }
    conditionNum = selectEffect;
    goto create;
keep:
    if ( cep )
    {
        if ( conditionNum == cep->now )
        {
            return;
        }
        killConditionEffect( cep );
    }
create:
    conditionEffect = setConditionEffect( this );
}

/*
================
ccChar::ClearConditionEffect
================
*/
void ccChar::ClearConditionEffect()
{
    if ( conditionEffect != 0 ) {
        deleteConditionEffect( (ccConditionEffect *)conditionEffect );
        conditionEffect = 0;
    }
    conditionNum = -1;
}

/*
================
ccChar::CheckCharAttribute
================
*/
#ifdef NON_MATCHING // 005701d0 CheckCharAttribute__6ccCharFi OPEN: 8 of 135 words, register/schedule: retail keeps the base pointer in a0 and the type in v1 (mine swaps them)
int ccChar::CheckCharAttribute( int flag )
{
    ccAttribute *att;
    int mn;
    int an;

    if ( base->type & 0x4 )
    {
        att = &ccGetCharParam( base->id )->elm.attribute;
    }
    else if ( base->type & 0x60 )
    {
        att = &ccGetEnemyParam( base->id )->elm.attribute;
    }
    else if ( base->type & 0x80 )
    {
        att = &ccGetBossParam( base->id )->elm.attribute;
    }
    else
    {
        return -1;
    }
    mn = att->soil;
    an = 2;
    if ( mn < att->water )
    {
        mn = att->water;
        an = 3;
    }
    else if ( mn == att->water )
    {
        an = -1;
    }
    if ( mn < att->fire )
    {
        mn = att->fire;
        an = 4;
    }
    else if ( mn == att->fire )
    {
        an = -1;
    }
    if ( mn < att->wind )
    {
        mn = att->wind;
        an = 5;
    }
    else if ( mn == att->wind )
    {
        an = -1;
    }
    if ( mn < att->thunder )
    {
        mn = att->thunder;
        an = 6;
    }
    else if ( mn == att->thunder )
    {
        an = -1;
    }
    if ( mn < att->dark )
    {
        mn = att->dark;
        an = 7;
    }
    else if ( mn == att->dark )
    {
        an = -1;
    }
    if ( an >= 0 && flag )
    {
        if ( an == 2 )
        {
            an = 5;
        }
        else if ( an == 5 )
        {
            an = 2;
        }
        else if ( an == 3 )
        {
            an = 4;
        }
        else if ( an == 4 )
        {
            an = 3;
        }
        else if ( an == 6 )
        {
            an = 7;
        }
        else if ( an == 7 )
        {
            an = 6;
        }
    }
    return an;
}
#endif

/*
================
ccClearParamElement
================
*/
void ccClearParamElement( ccCharParamElement *p )
{
    ccBattleAbility *bt;
    ccAttribute *at;
    ccTolerance *to;

    bt = &p->battleAbility;
    bt->pAtk = 0;
    bt->pDef = 0;
    bt->pHit = 0;
    bt->pEva = 0;
    bt->mAtk = 0;
    bt->mDef = 0;
    bt->mHit = 0;
    bt->mEva = 0;
    at = &p->attribute;
    at->soil = 0;
    at->water = 0;
    at->fire = 0;
    at->wind = 0;
    at->thunder = 0;
    at->dark = 0;
    to = &p->tolerance;
    to->spirit = 0;
    to->body = 0;
}

/*
================
ccAddParamElement
================
*/
void ccAddParamElement( ccCharParamElement *d, ccCharParamElement *s, int limMax, int limMin )
{
    ccAddBattleAbility( &d->battleAbility, &s->battleAbility, limMax, limMin );
    ccAddAttribute( &d->attribute, &s->attribute, limMax, limMin );
    ccAddTolerance( &d->tolerance, &s->tolerance, limMax, limMin );
}

/*
================
ccAddBattleAbility
================
*/
void ccAddBattleAbility( ccBattleAbility *d, ccBattleAbility *s, int limMax, int limMin )
{
    d->pAtk += s->pAtk;
    if ( limMax < d->pAtk )
        d->pAtk = limMax;
    else if ( d->pAtk < limMin )
        d->pAtk = limMin;
    d->pDef += s->pDef;
    if ( limMax < d->pDef )
        d->pDef = limMax;
    else if ( d->pDef < limMin )
        d->pDef = limMin;
    d->pHit += s->pHit;
    if ( limMax < d->pHit )
        d->pHit = limMax;
    else if ( d->pHit < limMin )
        d->pHit = limMin;
    d->pEva += s->pEva;
    if ( limMax < d->pEva )
        d->pEva = limMax;
    else if ( d->pEva < limMin )
        d->pEva = limMin;
    d->mAtk += s->mAtk;
    if ( limMax < d->mAtk )
        d->mAtk = limMax;
    else if ( d->mAtk < limMin )
        d->mAtk = limMin;
    d->mDef += s->mDef;
    if ( limMax < d->mDef )
        d->mDef = limMax;
    else if ( d->mDef < limMin )
        d->mDef = limMin;
    d->mHit += s->mHit;
    if ( limMax < d->mHit )
        d->mHit = limMax;
    else if ( d->mHit < limMin )
        d->mHit = limMin;
    d->mEva += s->mEva;
    if ( limMax < d->mEva )
        d->mEva = limMax;
    else if ( d->mEva < limMin )
        d->mEva = limMin;
}

/*
================
ccAddAttribute
================
*/
void ccAddAttribute( ccAttribute *d, ccAttribute *s, int limMax, int limMin )
{
    d->soil += s->soil;
    if ( limMax < d->soil )
        d->soil = limMax;
    else if ( d->soil < limMin )
        d->soil = limMin;
    d->water += s->water;
    if ( limMax < d->water )
        d->water = limMax;
    else if ( d->water < limMin )
        d->water = limMin;
    d->fire += s->fire;
    if ( limMax < d->fire )
        d->fire = limMax;
    else if ( d->fire < limMin )
        d->fire = limMin;
    d->wind += s->wind;
    if ( limMax < d->wind )
        d->wind = limMax;
    else if ( d->wind < limMin )
        d->wind = limMin;
    d->thunder += s->thunder;
    if ( limMax < d->thunder )
        d->thunder = limMax;
    else if ( d->thunder < limMin )
        d->thunder = limMin;
    d->dark += s->dark;
    if ( limMax < d->dark )
        d->dark = limMax;
    else if ( d->dark < limMin )
        d->dark = limMin;
}

/*
================
ccAddTolerance
================
*/
void ccAddTolerance( ccTolerance *d, ccTolerance *s, int limMax, int limMin )
{
    d->spirit += s->spirit;
    if ( limMax < d->spirit )
        d->spirit = limMax;
    else if ( d->spirit < limMin )
        d->spirit = limMin;
    d->body += s->body;
    if ( limMax < d->body )
        d->body = limMax;
    else if ( d->body < limMin )
        d->body = limMin;
}

/*
================
ccMulBattleAbility
================
*/
void ccMulBattleAbility( ccBattleAbility *d, ccBattleAbility *s, int m )
{
    d->pAtk += s->pAtk * m;
    if ( d->pAtk > 999 )
    {
        d->pAtk = 999;
    }
    else if ( d->pAtk < 0 )
    {
        d->pAtk = 0;
    }
    d->pDef += s->pDef * m;
    if ( d->pDef > 999 )
    {
        d->pDef = 999;
    }
    else if ( d->pDef < 0 )
    {
        d->pDef = 0;
    }
    d->pHit += s->pHit * m;
    if ( d->pHit > 999 )
    {
        d->pHit = 999;
    }
    else if ( d->pHit < 0 )
    {
        d->pHit = 0;
    }
    d->pEva += s->pEva * m;
    if ( d->pEva > 999 )
    {
        d->pEva = 999;
    }
    else if ( d->pEva < 0 )
    {
        d->pEva = 0;
    }
    d->mAtk += s->mAtk * m;
    if ( d->mAtk > 999 )
    {
        d->mAtk = 999;
    }
    else if ( d->mAtk < 0 )
    {
        d->mAtk = 0;
    }
    d->mDef += s->mDef * m;
    if ( d->mDef > 999 )
    {
        d->mDef = 999;
    }
    else if ( d->mDef < 0 )
    {
        d->mDef = 0;
    }
    d->mHit += s->mHit * m;
    if ( d->mHit > 999 )
    {
        d->mHit = 999;
    }
    else if ( d->mHit < 0 )
    {
        d->mHit = 0;
    }
    d->mEva += s->mEva * m;
    if ( d->mEva > 999 )
    {
        d->mEva = 999;
    }
    else if ( d->mEva < 0 )
    {
        d->mEva = 0;
    }
}

/*
================
ccMulAttribute
================
*/
void ccMulAttribute( ccAttribute *d, ccAttribute *s, int m )
{
    d->soil += s->soil * m;
    if ( d->soil > 999 )
    {
        d->soil = 999;
    }
    else if ( d->soil < 0 )
    {
        d->soil = 0;
    }
    d->water += s->water * m;
    if ( d->water > 999 )
    {
        d->water = 999;
    }
    else if ( d->water < 0 )
    {
        d->water = 0;
    }
    d->fire += s->fire * m;
    if ( d->fire > 999 )
    {
        d->fire = 999;
    }
    else if ( d->fire < 0 )
    {
        d->fire = 0;
    }
    d->wind += s->wind * m;
    if ( d->wind > 999 )
    {
        d->wind = 999;
    }
    else if ( d->wind < 0 )
    {
        d->wind = 0;
    }
    d->thunder += s->thunder * m;
    if ( d->thunder > 999 )
    {
        d->thunder = 999;
    }
    else if ( d->thunder < 0 )
    {
        d->thunder = 0;
    }
    d->dark += s->dark * m;
    if ( d->dark > 999 )
    {
        d->dark = 999;
    }
    else if ( d->dark < 0 )
    {
        d->dark = 0;
    }
}

/*
================
ccSetBeffToCondition
================
*/
void ccSetBeffToCondition( ccCondition *d, ccBattleEffect *s )
{
    if ( d->drainHP < s->drainHP )
        d->drainHP = s->drainHP;
    if ( d->drainSP < s->drainSP )
        d->drainSP = s->drainSP;
    if ( d->critical < s->critical )
        d->critical = s->critical;
    if ( d->dying < s->dying )
        d->dying = s->dying;
    if ( d->invincible < s->invincible )
        d->invincible = s->invincible;
}

/*
================
ccGetCharParam
================
*/
ccSpcParam *ccGetCharParam( int i )
{
    return &saveData->spcParam[i];
}

/*
================
ccGetEnemyParam
================
*/
ccEnemyParamData *ccGetEnemyParam( int i )
{
    return &enemyTbl[i].param;
}

/*
================
ccGetNpcParam
================
*/
ccNpcParam *ccGetNpcParam( int i )
{
    return &npcTbl[i].param;
}

/*
================
ccGetGimmickParam
================
*/
ccGimmickParam *ccGetGimmickParam( int i )
{
    return &gimmickTbl[i].param;
}

/*
================
ccGetSkillParam
================
*/
ccSkillParam *ccGetSkillParam( int i )
{
    return &skillTbl[i];
}

/*
================
ccGetItemParam
================
*/
ccItemParam *ccGetItemParam( int i )
{
    int low;
    ccItemParam *it;
    int hi;

    hi = i >> 16;
    low = i & 0xffff;
    switch ( hi ) {
    case 10:
        it = itemTblR;
        break;
    case 11:
        it = itemTblD;
        break;
    case 12:
        it = itemTblU;
        break;
    case 13:
        it = itemTblX;
        break;
    case 14:
        it = itemTblT;
        break;
    case 15:
        it = itemTblE;
        break;
    }
    return &it[low];
}

/*
================
ccGetEquipHeadParam
================
*/
ccEquipmentParam *ccGetEquipHeadParam( int i )
{
    return &equipmentHeadTbl[i];
}

/*
================
ccGetEquipBodyParam
================
*/
ccEquipmentParam *ccGetEquipBodyParam( int i )
{
    return &equipmentBodyTbl[i];
}

/*
================
ccGetEquipArmParam
================
*/
ccEquipmentParam *ccGetEquipArmParam( int i )
{
    return &equipmentArmTbl[i];
}

/*
================
ccGetEquipLegParam
================
*/
ccEquipmentParam *ccGetEquipLegParam( int i )
{
    return &equipmentLegTbl[i];
}

/*
================
ccGetEquipWeapon1Param
================
*/
ccEquipmentParam *ccGetEquipWeapon1Param( int i )
{
    return &equipmentWeapon1Tbl[i];
}

/*
================
ccGetEquipWeapon2Param
================
*/
ccEquipmentParam *ccGetEquipWeapon2Param( int i )
{
    return &equipmentWeapon2Tbl[i];
}

/*
================
ccGetEquipWeapon3Param
================
*/
ccEquipmentParam *ccGetEquipWeapon3Param( int i )
{
    return &equipmentWeapon3Tbl[i];
}

/*
================
ccGetEquipWeapon4Param
================
*/
ccEquipmentParam *ccGetEquipWeapon4Param( int i )
{
    return &equipmentWeapon4Tbl[i];
}

/*
================
ccGetEquipWeapon5Param
================
*/
ccEquipmentParam *ccGetEquipWeapon5Param( int i )
{
    return &equipmentWeapon5Tbl[i];
}

/*
================
ccGetEquipWeapon6Param
================
*/
ccEquipmentParam *ccGetEquipWeapon6Param( int i )
{
    return &equipmentWeapon6Tbl[i];
}

/*
================
ccGetEquipParam
================
*/
ccEquipmentParam *ccGetEquipParam( int type, int i )
{
    ccEquipmentParam *eq;

    eq = 0;
    switch ( type ) {
    case 6:
        eq = &equipmentHeadTbl[i];
        break;
    case 7:
        eq = &equipmentBodyTbl[i];
        break;
    case 8:
        eq = &equipmentArmTbl[i];
        break;
    case 9:
        eq = &equipmentLegTbl[i];
        break;
    case 0:
        eq = &equipmentWeapon1Tbl[i];
        break;
    case 1:
        eq = &equipmentWeapon2Tbl[i];
        break;
    case 2:
        eq = &equipmentWeapon3Tbl[i];
        break;
    case 3:
        eq = &equipmentWeapon4Tbl[i];
        break;
    case 4:
        eq = &equipmentWeapon5Tbl[i];
        break;
    case 5:
        eq = &equipmentWeapon6Tbl[i];
        break;
    }
    return eq;
}

/*
================
ccGetEquipParam
================
*/
ccEquipmentParam *ccGetEquipParam( int i )
{
    int low;
    int hi;

    hi = i >> 16;
    low = i & 0xffff;
    return ccGetEquipParam( hi, low );
}

/*
================
ccGetJobWeaponParam
================
*/
ccEquipmentParam *ccGetJobWeaponParam( int job, int i )
{
    ccEquipmentParam *ep;

    ep = 0;
    switch ( job ) {
    case 0:
        ep = &equipmentWeapon1Tbl[i];
        break;
    case 1:
        ep = &equipmentWeapon2Tbl[i];
        break;
    case 2:
        ep = &equipmentWeapon3Tbl[i];
        break;
    case 3:
        ep = &equipmentWeapon4Tbl[i];
        break;
    case 4:
        ep = &equipmentWeapon5Tbl[i];
        break;
    case 5:
        ep = &equipmentWeapon6Tbl[i];
        break;
    }
    return ep;
}

/*
================
ccGetJobWeaponCategory
================
*/
int ccGetJobWeaponCategory( int job )
{
    int wt;

    wt = 0;
    switch ( job ) {
    case 0:
        wt = 0;
        break;
    case 1:
        wt = 1;
        break;
    case 2:
        wt = 2;
        break;
    case 3:
        wt = 3;
        break;
    case 4:
        wt = 4;
        break;
    case 5:
        wt = 5;
        break;
    }
    return wt;
}

/*
================
ccGetBossParam
================
*/
ccBossParamData *ccGetBossParam( int i )
{
    return &bossTbl[i];
}

/*
================
ccExpDistributor
================
*/
#ifdef NON_MATCHING // 00571290 ccExpDistributor__Fs OPEN: 135 of 151 words, size/frame: the erosion decrement compiles with a short truncation of the unsigned remainder and a second saveData load that retail lacks, which shifts the rest of the body
void ccExpDistributor( short lv )
{
    int exp;
    int dlv;
    float pos[4];
    int n;
    int i;
    ccSpcParam *sp;
    ccChar *pc;

    saveData->erosion -= ccSys->count % 3 + 2;
    if ( saveData->erosion < 0 )
    {
        saveData->erosion = 0;
    }
    for ( i = 0; i < 18; i++ )
    {
        n = checkPartyMenberNum( i );
        if ( n != -1 )
        {
            int exp;
            int dlv;

            pc = ccPartyManager.memberChar[n];
            if ( pc->condition.dead == 0 && pc->base->level < 99 )
            {
                dlv = lv - pc->base->level;
                if ( dlv < -10 )
                {
                    dlv = -10;
                }
                else if ( dlv > 10 )
                {
                    dlv = 10;
                }
                exp = expCalcTbl[dlv + 10];
                pc->base->exp += exp;
                sceVu0CopyVector( pos, pc->pos );
                ccEntryFlyFontNewExp( 19, exp, pos, pc );
            }
        }
        else if ( ( saveData->partyMemberFlag & ( 1 << i ) ) && ( saveData->partyMemberExp & ( 1 << i ) ) )
        {
            sp = &saveData->spcParam[i];
            if ( sp->base.level < 99 )
            {
                dlv = lv - sp->base.level;
                if ( dlv < -10 )
                {
                    dlv = -10;
                }
                else if ( dlv > 10 )
                {
                    dlv = 10;
                }
                exp = expCalcTbl[dlv + 10] * 60 / 100;
                sp->base.exp += exp;
            }
        }
    }
}
#endif

/*
================
ccHitMarkDisp
================
*/
void ccHitMarkDisp( ccChar *v, ccChar *p )
{
    short flip;
    float pos[4];
    float rot[4];
    float a[4];
    float b[4];

    if ( !v || !ccCheckTarget( v ) )
    {
        return;
    }
    if ( !p || !ccCheckTarget( p ) )
    {
        return;
    }
    sceVu0CopyVector( a, v->pos );
    a[2] += 0.5f * v->base->height;
    sceVu0CopyVector( b, p->pos );
    b[2] += 0.5f * p->base->height;
    sceVu0SubVector( pos, b, a );
    sceVu0Normalize( pos, pos );
    sceVu0ScaleVector( pos, pos, v->base->width );
    sceVu0AddVector( pos, pos, a );
    effHitMark( pos );
    ccVu0ZeroVector( rot );
    v->hitFlip = v->hitFlip ? 0 : 1;
    flip = v->hitFlip ? 4096 : -4096;
    rot[1] = DEG2RAD( flip );
    if ( v == p )
    {
        sceVu0CopyVector( b, v->dirc );
        rot[2] = b[2];
    }
    else
    {
        sceVu0CopyVector( a, v->pos );
        a[2] = 0.0f;
        sceVu0CopyVector( b, p->pos );
        b[2] = 0.0f;
        sceVu0SubVector( b, b, a );
        rot[2] = DEG2RAD( RAD2DEG( atan2f( b[1], b[0] ) ) + 0x4000 );
    }
    effHitRing( pos, rot );
    if ( v == p )
    {
        sceVu0CopyVector( b, v->dirc );
        rot[2] = b[2];
        if ( v->hitFlip )
        {
            rot[2] = DEG2RAD( RAD2DEG( b[2] ) - 0x4000 );
        }
        else
        {
            rot[2] = DEG2RAD( RAD2DEG( b[2] ) + 0x4000 );
        }
    }
    else if ( v->hitFlip )
    {
        rot[2] = atan2f( b[1], b[0] );
    }
    else
    {
        rot[2] = DEG2RAD( RAD2DEG( atan2f( b[1], b[0] ) ) - 0x8000 );
    }
    rot[0] = DEG2RAD( -4096 );
    effHitPhoton( pos, rot );
}

/*
================
ToleranceBlocks

INVENTED NAME: stands in for the inline helper retail expands twice in
ccCheckConditionSkillSuccess (a rolled tolerance check).
================
*/
static inline void ToleranceRoll( int tol, int &ret )
{
    if ( tol > 999 )
    {
        ret = 0;
    }
    else if ( rand() % 1000 + 100 < tol )
    {
        ret = 0;
    }
}

/*
================
ccCheckConditionSkillSuccess
================
*/
#ifdef NON_MATCHING // 00571830 ccCheckConditionSkillSuccess__FP6ccChari OPEN: 28 of 116 words, register/schedule: retail keeps t live so tot lands in s2 and the range tests branch on at (sltiu at), mine uses v0 and s0; ToleranceRoll is an invented stand-in helper
int ccCheckConditionSkillSuccess( ccChar *t, int s )
{
    ccTolerance *tot;
    int charType;
    int ret;

    if ( ccCheckTarget( t ) == 0 )
    {
        return 0;
    }
    ret = 1;
    charType = t->base->type;
    if ( charType & 0x7 )
    {
        tot = &( (ccSpcParam *)t->personality )->real.tolerance;
    }
    else if ( charType & 0x60 )
    {
        tot = &( (ccEnemyParam *)t->personality )->real.tolerance;
    }
    else if ( charType & 0x80 )
    {
        tot = &( (ccBossParam *)t->personality )->real.tolerance;
    }
    else
    {
        return 0;
    }
    if ( (unsigned int)( s - 156 ) < 3 || (unsigned int)( s - 163 ) < 3 || (unsigned int)( s - 169 ) < 5 || s == 174 )
    {
        ToleranceRoll( tot->body, ret );
    }
    if ( (unsigned int)( s - 159 ) < 4 || (unsigned int)( s - 166 ) < 2 || s == 168 )
    {
        ToleranceRoll( tot->spirit, ret );
    }
    return ret;
}
#endif

/*
================
ccSetLevelParam
================
*/
#ifdef NON_MATCHING // 00571a00 ccSetLevelParam__FP10ccSpcParami OPEN: 85 of 231 words, size/frame: the level-down tolerance subtraction is open-coded here; retail negates both deltas before either add, and the 4-word size difference shifts every later word
void ccSetLevelParam( ccSpcParam *p, int lvs )
{
    ccCharParamElement *elm;
    ccLevelUpTbl *tbl;
    int lv;
    int i;
    ccCharBaseParam *base;
    ccBattleAbility ba;
    ccAttribute atr;

    elm = &p->elm;
    tbl = &LevelUpParamTbl[p->base.id];
    lv = lvs - p->base.level;
    if ( lv > 0 )
    {
        ccMulBattleAbility( &elm->battleAbility, &tbl->battleAbility, lv );
        ccMulAttribute( &elm->attribute, &tbl->attribute, lv );
        elm->tolerance.spirit += tbl->tolerance.spirit * lv;
        if ( elm->tolerance.spirit > 999 )
        {
            elm->tolerance.spirit = 999;
        }
        else if ( elm->tolerance.spirit < 0 )
        {
            elm->tolerance.spirit = 0;
        }
        elm->tolerance.body += tbl->tolerance.body * lv;
        if ( elm->tolerance.body > 999 )
        {
            elm->tolerance.body = 999;
        }
        else if ( elm->tolerance.body < 0 )
        {
            elm->tolerance.body = 0;
        }
        p->maxHP += tbl->maxHP * lv;
        p->maxSP += tbl->maxSP * lv;
    }
    else if ( lv < 0 )
    {
        lv = -lv;
        for ( i = 0; i < lv; i++ )
        {
            base = &p->base;
            base->level--;
            if ( base->level <= 0 )
            {
                base->level = 1;
                break;
            }
            ba.pAtk = -tbl->battleAbility.pAtk;
            ba.pDef = -tbl->battleAbility.pDef;
            ba.pHit = -tbl->battleAbility.pHit;
            ba.pEva = -tbl->battleAbility.pEva;
            ba.mAtk = -tbl->battleAbility.mAtk;
            ba.mDef = -tbl->battleAbility.mDef;
            ba.mHit = -tbl->battleAbility.mHit;
            ba.mEva = -tbl->battleAbility.mEva;
            ccAddBattleAbility( &elm->battleAbility, &ba, 999, 0 );
            atr.soil = -tbl->attribute.soil;
            atr.water = -tbl->attribute.water;
            atr.fire = -tbl->attribute.fire;
            atr.wind = -tbl->attribute.wind;
            atr.thunder = -tbl->attribute.thunder;
            atr.dark = -tbl->attribute.dark;
            ccAddAttribute( &elm->attribute, &atr, 999, 0 );
            elm->tolerance.spirit += -tbl->tolerance.spirit;
            if ( elm->tolerance.spirit > 999 )
            {
                elm->tolerance.spirit = 999;
            }
            else if ( elm->tolerance.spirit < 0 )
            {
                elm->tolerance.spirit = 0;
            }
            elm->tolerance.body += -tbl->tolerance.body;
            if ( elm->tolerance.body > 999 )
            {
                elm->tolerance.body = 999;
            }
            else if ( elm->tolerance.body < 0 )
            {
                elm->tolerance.body = 0;
            }
            p->maxHP -= tbl->maxHP;
            p->maxSP -= tbl->maxSP;
        }
    }
    if ( p->maxHP < 1 )
    {
        p->maxHP = 1;
    }
    if ( p->maxHP > 9999 )
    {
        p->maxHP = 9999;
    }
    if ( p->maxSP < 1 )
    {
        p->maxSP = 1;
    }
    if ( p->maxSP > 999 )
    {
        p->maxSP = 999;
    }
    p->base.level = lvs;
}
#endif


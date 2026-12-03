// uprollstr.cpp -- scrolling text lines (ccUprollStr) and the floating damage/recovery numbers built on them

#include "source/uprollstr.h"
#include "source/camera.h"
#include "source/boss.h"
#include "source/common.h"
#include "source/party.h"
#include "system/font.h"
#include "system/system.h"
#include "system/sysview.h"

/*
================
SetFontColor

invented name: sets the font's first vertex colour from a ccSpriteColorTable entry
(retail inlines it; it belongs to ccSprite)
================
*/
static inline void SetFontColor( ccFont *f, int idx )
{
    unsigned long col = ccSpriteColorTable[idx];

    f->color[0][0] = ( col & 0xff ) | ( ( col & 0xff00 ) << 24 );
    f->color[0][1] = ( f->color[0][1] & 0xffffffff00000000 ) | ( ( col & 0xff0000 ) >> 16 );
}

/*
================
ScaleFont

invented name: scales the font's size and centre
(retail inlines it; it belongs to ccSprite)
================
*/
static inline void ScaleFont( ccFont *f, float sx, float sy )
{
    f->sx *= sx;
    f->sy *= sy;
    f->cx *= sx;
    f->cy *= sy;
}

/*
================
SetFontAlpha

invented name: sets the font's first vertex alpha
(retail inlines it; it belongs to ccSprite)
================
*/
static inline void SetFontAlpha( ccFont *f, int a )
{
    f->color[0][1] = ( f->color[0][1] & 0xff ) | ( (unsigned long)a << 32 );
}

/*
================
ccUprollStr::ccUprollStr
================
*/
ccUprollStr::ccUprollStr()
{
    int i;

    for ( i = 0; i < 16; i++ )
    {
        line[i].str[0] = 0;
        line[i].alphaCnt = 0;
        line[i].alpha = 0;
        line[i].color = 2;
        line[i].ftype = 0;
        line[i].lx = 0;
        line[i].ly = 0;
        line[i].addly = 0;
        line[i].sx = 1.0f;
        line[i].sy = 1.0f;
    }
    lineTop = 0;
    lineNum = 0;
    x = 0;
    y = 0;
    dispSw = 1;
}

/*
================
ccUprollStr::AddStr
================
*/
void ccUprollStr::AddStr( char const *str, int fontColor, int fontType, float _sx, float _sy )
{
    ccUprollStrLine *oldl;
    ccUprollStrLine *newl;
    char *sp0;
    char *spE;
    int len;
    int u;
    int v;

    oldl = &line[lineTop];
    lineTop = lineTop < 15 ? lineTop + 1 : 0;
    lineNum = lineNum < 16 ? lineNum + 1 : 16;
    newl = &line[lineTop];
    sp0 = newl->str;
    spE = newl->str + 15;
    while ( *str && sp0 < spE )
    {
        *sp0 = *str;
        sp0++;
        str++;
    }
    *sp0 = 0;
    len = sp0 - newl->str;
    newl->alphaCnt = 24;
    newl->alpha = 128;
    newl->color = fontColor;
    newl->ftype = fontType;
    font->SetType( fontType & 15 );
    u = font->su;
    v = font->sv;
    u = (int)( _sx * ( u << 4 ) );
    v = (int)( _sy * ( v << 4 ) );
    newl->lx = -( len * u ) / 2;
    newl->ly = 0;
    newl->sx = _sx;
    newl->sy = _sy;
    if ( oldl->ly < v + 16 )
    {
        oldl->addly = v + 16 - oldl->ly;
    }
    newl->addly = 288;
}

/*
================
ccUprollStr::Draw
================
*/
#ifdef NON_MATCHING // 0051b320 Draw__11ccUprollStrFv OPEN: class register/schedule or referent (same calls, branches, size, frame), 45 of 130 words: retail names the font, colour and position arguments in other registers (a2/a3 colour temporaries, the font pointer loaded in s4 before the line offset) and stores dx before dy after the fptosi call; a position helper fixes the order but loses a saved register
void ccUprollStr::Draw()
{
    int lnum;
    ccUprollStrLine *now;
    int lx;
    int ly;
    int i;
    float sx;
    float sy;

    lnum = lineNum;
    if ( dispSw && lnum )
    {
        now = &line[lineTop];
        lx = x << 4;
        ly = y << 4;
        for ( i = 0; i < lnum; i++ )
        {
            font->SetType( now->ftype & 15 );
            sy = now->sy;
            sx = now->sx;
            ScaleFont( font, sx, sy );
            font->ctrl |= 0x10;
            SetFontColor( font, now->color );
            ly -= now->ly;
            font->dx = ( lx + now->lx ) >> 4;
            font->dy = ( ly >> 4 ) - (int)font->sy;
            SetFontAlpha( font, now->alpha );
            font->MakePacketStr( now->str, 0 );
            now--;
            if ( now < line )
            {
                now = &line[15];
            }
        }
    }
}
#endif

/*
================
ccUprollStr::Ctrl
================
*/
void ccUprollStr::Ctrl()
{
    int lnum;
    ccUprollStrLine *now;
    int i;
    int ly;
    int displine;
    int yd;
    int alpha;

    lnum = lineNum;
    if ( lnum )
    {
        now = &line[lineTop];
        ly = 0;
        displine = 0;
        for ( i = 0; i < lnum; i++ )
        {
            if ( now->addly != 0 )
            {
                yd = now->addly >> 2;
                if ( yd == 0 )
                {
                    yd = 1;
                }
                now->ly += yd;
                now->addly -= yd;
            }
            ly += now->ly;
            now->alphaCnt--;
            if ( now->alphaCnt < -8 )
            {
                alpha = 0;
            }
            else if ( now->alphaCnt < 0 )
            {
                alpha = ( ( now->alphaCnt + 8 ) * 128 ) / 8;
                displine = i + 1;
            }
            else
            {
                alpha = 128;
                displine = i + 1;
            }
            if ( ly > 2560 )
            {
                break;
            }
            if ( ly > 1280 )
            {
                alpha -= ( ( ly - 1280 ) * 8 ) / 80;
                if ( alpha < 0 )
                {
                    alpha = 0;
                }
                else
                {
                    displine = i + 1;
                }
            }
            now->alpha = alpha;
            now--;
            if ( now < line )
            {
                now = &line[15];
            }
        }
        lineNum = displine;
    }
}

/*
================
ccDamUprStr::ResetAll
================
*/
void ccDamUprStr::ResetAll()
{
    ccList2 *nextl;
    ccList2 *nowl;

    for ( nowl = root.next; nowl != &root; nowl = nextl )
    {
        nextl = nowl->next;
        delete (ccDamUprStr *)nowl;
    }
}

/*
================
ccDamUprStr::CtrlAll
================
*/
#ifdef NON_MATCHING // 0051b780 CtrlAll__11ccDamUprStrFv OPEN: 40 of 231 words, same calls/branches/size/frame; left: retail keeps nowl/damupr in s3 (this build s1, n and meterOfsY rotate with it; every order of the locals tried), and after the delete retail branches to a padded label then to the loop test where this build branches straight to the test; also control flow: branch 5 of 24 lands in another block (retail +0x8c)
void ccDamUprStr::CtrlAll()
{
    ccList2 *nowl;
    ccList2 *nextl;
    ccDamUprStr *damupr;
    float vec[4];
    float vec2[4];
    int ivec[4];
    unsigned int chtype;
    int f;
    int tpc;
    int meterOfsY;
    int n;
    int n1;

    for ( nowl = root.next; nowl != &root; nowl = nextl )
    {
        nextl = nowl->next;
        damupr = (ccDamUprStr *)nowl;
        if ( damupr->ch )
        {
            if ( ccCheckTarget( damupr->ch ) == 0 )
            {
                if ( damupr->uproll.lineNum == 0 )
                {
                    delete damupr;
                    continue;
                }
            }
            else
            {
                chtype = damupr->ch->base->type;
                meterOfsY = 0;
                if ( chtype & 2 )
                {
                    if ( checkCameraID() == 1 && checkCameraType() == 1 )
                    {
                        tpc = damupr->ch->base->id;
                        n = checkPartyMenberNum( tpc );
                        n1 = ccConditionIconNum( damupr->ch ) + 4;
                        damupr->uproll.x = n * 170 + 60;
                        damupr->uproll.y = 360 - ( n1 / 5 ) * 32;
                        damupr->uproll.dispSw = 1;
                        goto ctrl;
                    }
                    sceVu0CopyVector( vec, damupr->ch->pos );
                }
                else
                {
                    sceVu0CopyVector( vec, damupr->ch->pos );
                    vec[2] += 0.9f * damupr->ch->base->height;
                    meterOfsY = 16;
                }
                {
                    f = 0;
                    ccVu0ClearVector( vec2 );
                    vec2[2] = 160.0f;
                    if ( ccCalcTagPosChar( damupr->ch, ivec, vec2, 1 ) == 1 )
                    {
                        sceVu0AddVector( vec, vec, FZeroVector );
                        vec[3] = 1.0f;
                        sceVu0RotTransPers( ivec, sysLayer.view->world_screen, vec, 0 );
                        if ( (unsigned int)ivec[2] < 0x0fffffff && ivec[2] > 0 )
                        {
                            ivec[0] = (int)( (float)ivec[0] - 28672.0f );
                            ivec[0] /= 16;
                            ivec[1] -= 32768;
                            ivec[1] += 3584;
                            ivec[1] /= 16;
                        }
                        if ( ivec[0] < 26 )
                        {
                            ivec[0] = 26;
                        }
                        else if ( ivec[0] > 486 )
                        {
                            ivec[0] = 486;
                        }
                        if ( ivec[1] < 90 )
                        {
                            ivec[1] = 90;
                        }
                        else if ( ivec[1] > 436 )
                        {
                            ivec[1] = 436;
                        }
                        damupr->uproll.x = ivec[0];
                        damupr->uproll.y = ivec[1] + meterOfsY;
                        f = 1;
                    }
                    damupr->uproll.dispSw = f != 0;
                }
            }
ctrl:
            damupr->uproll.Ctrl();
        }
    }
}
#endif

/*
================
ccDamUprStr::DrawAll
================
*/
void ccDamUprStr::DrawAll()
{
    ccDamUprStr *damupr;
    ccList2 *nowl;

    for ( nowl = root.next; nowl != &root; nowl = nowl->next )
    {
        damupr = (ccDamUprStr *)nowl;
        damupr->uproll.Draw();
    }
}

/*
================
ccDamUprStr::AddStr
================
*/
ccDamUprStr *ccDamUprStr::AddStr( char const *str, int col, int ftype, ccChar *ch, float sx, float sy )
{
    ccDamUprStr *damupr;

    damupr = Find( ch );
    if ( damupr == 0 )
    {
        damupr = new ccDamUprStr;
        damupr->ch = ch;
    }
    damupr->uproll.AddStr( str, col, ftype, sx, sy );
    damupr->uproll.dispSw = 0;
    return damupr;
}

/*
================
ccConditionIconNum
================
*/
#ifdef NON_MATCHING // 0051bcb0 ccConditionIconNum__FP6ccChar OPEN: class register/schedule or referent (same calls, branches, size, frame), 52 of 265 words: retail keeps i in a0 and n1 in a3 (ours the reverse), the base-type flags in a3, and loads speedValue before the 1.0f constant; no order of the five leading locals fixes i/n1
int ccConditionIconNum( ccChar *cmnd )
{
    int n0;
    ccBattleAbility *bta;
    int n1;
    ccAttribute *atr;
    ccCondition *con;
    ccSpcParam *sprm;
    ccEnemyParam *eprm;
    ccBossParam *bprm;
    int i;

    n0 = 0;
    con = &cmnd->condition;
    bta = 0;
    atr = 0;
    if ( cmnd->base->type & 7 )
    {
        sprm = (ccSpcParam *)cmnd->personality;
        bta = &sprm->temp.battleAbility;
        atr = &sprm->temp.attribute;
    }
    else if ( cmnd->base->type & 0x60 )
    {
        eprm = (ccEnemyParam *)cmnd->personality;
        bta = &eprm->temp.battleAbility;
        atr = &eprm->temp.attribute;
    }
    else if ( cmnd->base->type & 0x80 )
    {
        bprm = (ccBossParam *)cmnd->personality;
        bta = &bprm->temp.battleAbility;
        atr = &bprm->temp.attribute;
    }
    for ( i = 0; i < 21; i++ )
    {
        n1 = -1;
        switch ( i )
        {
        case 0:
            if ( con->poison )
            {
                n1 = 0;
            }
            break;
        case 1:
            if ( con->curse )
            {
                n1 = 6;
            }
            break;
        case 2:
            if ( con->paralysis )
            {
                n1 = 1;
            }
            break;
        case 3:
            if ( con->sleep )
            {
                n1 = 5;
            }
            break;
        case 4:
            if ( con->confusion )
            {
                n1 = 4;
            }
            break;
        case 5:
            if ( con->charm )
            {
                n1 = 3;
            }
            break;
        case 6:
            if ( con->speed )
            {
                if ( con->speedValue < 1.0f )
                {
                    n1 = 2;
                }
                else if ( con->speedValue > 1.0f )
                {
                    n1 = 22;
                }
            }
            break;
        case 7:
            if ( bta->pAtk < 0 )
            {
                n1 = 7;
            }
            else if ( bta->pAtk > 0 )
            {
                n1 = 23;
            }
            break;
        case 8:
            if ( bta->pDef < 0 )
            {
                n1 = 8;
            }
            else if ( bta->pDef > 0 )
            {
                n1 = 24;
            }
            break;
        case 9:
            if ( bta->pHit < 0 )
            {
                n1 = 9;
            }
            else if ( bta->pHit > 0 )
            {
                n1 = 25;
            }
            break;
        case 10:
            if ( bta->mAtk < 0 )
            {
                n1 = 10;
            }
            else if ( bta->mAtk > 0 )
            {
                n1 = 26;
            }
            break;
        case 11:
            if ( bta->mDef < 0 )
            {
                n1 = 11;
            }
            else if ( bta->mDef > 0 )
            {
                n1 = 27;
            }
            break;
        case 12:
            if ( bta->mHit < 0 )
            {
                n1 = 12;
            }
            else if ( bta->mHit > 0 )
            {
                n1 = 28;
            }
            break;
        case 13:
            if ( atr->soil < 0 )
            {
                n1 = 13;
            }
            else if ( atr->soil > 0 )
            {
                n1 = 29;
            }
            break;
        case 14:
            if ( atr->water < 0 )
            {
                n1 = 14;
            }
            else if ( atr->water > 0 )
            {
                n1 = 30;
            }
            break;
        case 15:
            if ( atr->fire < 0 )
            {
                n1 = 15;
            }
            else if ( atr->fire > 0 )
            {
                n1 = 31;
            }
            break;
        case 16:
            if ( atr->wind < 0 )
            {
                n1 = 16;
            }
            else if ( atr->wind > 0 )
            {
                n1 = 32;
            }
            break;
        case 17:
            if ( atr->thunder < 0 )
            {
                n1 = 17;
            }
            else if ( atr->thunder > 0 )
            {
                n1 = 33;
            }
            break;
        case 18:
            if ( atr->dark < 0 )
            {
                n1 = 18;
            }
            else if ( atr->dark > 0 )
            {
                n1 = 34;
            }
            break;
        case 19:
            if ( con->regeneHP )
            {
                n1 = 20;
            }
            break;
        case 20:
            if ( con->regeneSP )
            {
                n1 = 21;
            }
            break;
        }
        if ( n1 != -1 )
        {
            n0++;
        }
    }
    return n0;
}
#endif

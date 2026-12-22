// world.cpp -- TODO: one-line purpose

#include "source/world.h"
#include "source/fractal.h"
#include "source/evmng.h"
#include "source/entctrl.h"
#include "source/world_man.h"
#include "source/field.h"
#include "source/fieldmesh.h"
#include "source/fobject.h"
#include "source/snow.h"
#include "system/libccs2.h"
#include "system/syshelper.h"
#include "system/system.h"
#include "system/font.h"
#include "system/sprite.h"
#include "system/sysview.h"
#include "system/syslayer.h"
#include "source/tobj.h"
#include "source/camera.h"
#include "source/calc.h"
#include "system/libhit.h"
#include "source/player.h"
#include "source/water.h"
#include "source/mother.h"
#include "source/sndlib.h"
#include "source/effect.h"
#include "system/fade.h"
#include <math.h>

// invented name: a map cell's place on the mini map, whose two halves of 40 cells each start at their own offset
static inline int MapCellPos( int *ofs, int n )
{
    return n >= 40 ? ofs[1] + ( n - 40 ) * 4 : ofs[0] + n * 4;
}

/*
================
WORLD::DrawKeyObjectOnMiniMap
================
*/
#ifdef NON_MATCHING // 005a1b60 DrawKeyObjectOnMiniMap__5WORLDFiiPiPif OPEN: 45 of 292 words, register: retail keeps a0/a1 free; exact with the unit in config/helper-regs.tsv
void WORLD::DrawKeyObjectOnMiniMap( int subx, int suby, int *xpos, int *ypos, float rate )
{
    int i;
    int circleX;
    int circleY;

    for ( i = 0; i < KeyObjNum; i++ )
    {
        if ( fobj2[i]->type == 1 )
        {
            SetSpriteTexel( minimap, KeyIconTBL[fieldType][fobj2[i]->idx].x, KeyIconTBL[fieldType][fobj2[i]->idx].y );
            SetSpriteSize( minimap, KeyIconTBL[fieldType][fobj2[i]->idx].w, KeyIconTBL[fieldType][fobj2[i]->idx].h );
            SetSpriteAlpha( minimap, 64.0f * rate );
            circleX = MapCellPos( xpos, 79 - fobj2[i]->mx );
            circleY = MapCellPos( ypos, fobj2[i]->my );
            SetSpritePosInt( minimap, circleX - subx - KeyIconTBL[fieldType][fobj2[i]->idx].ofsx,
                             circleY - suby - KeyIconTBL[fieldType][fobj2[i]->idx].ofsy );
            SetSpriteCenter( minimap, 0.0f, 0.0f );
            minimap->MakePacket( 0, 1 );
        }
        else if ( fobj2[i]->type == 2 )
        {
            SetSpriteTexel( minimap, SubIconTBL[fieldType][fobj2[i]->idx].x, SubIconTBL[fieldType][fobj2[i]->idx].y );
            SetSpriteSize( minimap, SubIconTBL[fieldType][fobj2[i]->idx].w, SubIconTBL[fieldType][fobj2[i]->idx].h );
            SetSpriteAlpha( minimap, 64.0f * rate );
            circleX = MapCellPos( xpos, 79 - fobj2[i]->mx );
            circleY = MapCellPos( ypos, fobj2[i]->my );
            SetSpritePosInt( minimap, circleX - subx - SubIconTBL[fieldType][fobj2[i]->idx].ofsx,
                             circleY - suby - SubIconTBL[fieldType][fobj2[i]->idx].ofsy );
            SetSpriteCenter( minimap, 0.0f, 0.0f );
            minimap->MakePacket( 0, 1 );
        }
    }
}
#endif

/*
================
WORLD::DrawSubObjectOnMiniMap
================
*/
#ifdef NON_MATCHING // 005a1ff0 DrawSubObjectOnMiniMap__5WORLDFiiPiPif OPEN: 47 of 326 words, register: retail keeps a0/a1 free; exact with the unit in config/helper-regs.tsv
void WORLD::DrawSubObjectOnMiniMap( int subx, int suby, int *xpos, int *ypos, float rate )
{
    int i;
    int j;
    int circleX;
    int circleY;

    for ( i = 0; i < 40; i++ )
    {
        for ( j = 0; j < 40; j++ )
        {
            if ( fobj[i][j] )
            {
                if ( fobj[i][j]->type == 3 )
                {
                    SetSpriteTexel( minimap, BaseIconTBL[fieldType][fobj[i][j]->idx].x, BaseIconTBL[fieldType][fobj[i][j]->idx].y );
                    SetSpriteSize( minimap, BaseIconTBL[fieldType][fobj[i][j]->idx].w, BaseIconTBL[fieldType][fobj[i][j]->idx].h );
                    SetSpriteAlpha( minimap, 64.0f * rate );
                    circleX = MapCellPos( xpos, 79 - fobj[i][j]->mx );
                    circleY = MapCellPos( ypos, fobj[i][j]->my );
                    SetSpritePosInt( minimap, circleX - subx - BaseIconTBL[fieldType][fobj[i][j]->idx].ofsx,
                                     circleY - suby - BaseIconTBL[fieldType][fobj[i][j]->idx].ofsy );
                    SetSpriteCenter( minimap, 0.0f, 0.0f );
                    minimap->MakePacket( 0, 1 );
                }
                else if ( fobj[i][j]->type == 4 )
                {
                    SetSpriteTexel( minimap, TreeIconTBL[fieldType][fobj[i][j]->idx].x, TreeIconTBL[fieldType][fobj[i][j]->idx].y );
                    SetSpriteSize( minimap, TreeIconTBL[fieldType][fobj[i][j]->idx].w, TreeIconTBL[fieldType][fobj[i][j]->idx].h );
                    SetSpriteCenter( minimap, TreeIconTBL[fieldType][fobj[i][j]->idx].ofsx,
                                     TreeIconTBL[fieldType][fobj[i][j]->idx].ofsy );
                    SetSpriteAlpha( minimap, 64.0f * rate );
                    circleX = MapCellPos( xpos, 79 - fobj[i][j]->mx );
                    circleY = MapCellPos( ypos, fobj[i][j]->my );
                    SetSpritePosInt( minimap, circleX - subx - TreeIconTBL[fieldType][fobj[i][j]->idx].ofsx,
                                     circleY - suby - TreeIconTBL[fieldType][fobj[i][j]->idx].ofsy );
                    SetSpriteCenter( minimap, 0.0f, 0.0f );
                    minimap->MakePacket( 0, 1 );
                }
            }
        }
    }
}
#endif

/*
================
WORLD::DrawLakeOnMiniMap
================
*/
#ifdef NON_MATCHING // 005a2510 DrawLakeOnMiniMap__5WORLDFiiPiPi OPEN: 16 of 204 words, register: event-area offsets and the other branch take other registers
void WORLD::DrawLakeOnMiniMap( int subx, int suby, int *xpos, int *ypos )
{
    float pos[4];
    int x;
    int y;
    int i;
    int circleX;
    int circleY;
    int posofs[18] = {
        0, 0, -160, 0, 160, 0, 0, -160, 0, 160,
        -160, -160, 160, -160, -160, 160, 160, 160,
    };

    SetSpriteTexel( minimap, 185, 13 );
    SetSpriteSize( minimap, 18, 18 );
    SetSpriteAlpha( minimap, 128 );
    if ( worldman->fieldMapMode == 1 )
    {
        sceVu0CopyVector( pos, plw.pw->pos );
        x = pos[0] / 300.0f;
        y = pos[1] / 300.0f;
        subx = x;
        suby = 80 - y;
        x = fobj2[water]->wp[0] / 300.0f;
        x = 160 - x;
        y = fobj2[water]->wp[1] / 300.0f;
        for ( i = 0; i < 9; i++ )
        {
            SetSpritePosInt( minimap, ( circleX = x + ( subx - 80 ) ) - 9 + posofs[i * 2], ( circleY = y + suby ) - 9 + posofs[i * 2 + 1] );
            SetSpriteCenter( minimap, 0.0f, 0.0f );
            minimap->MakePacket( 0, 1 );
        }
    }
    else
    {
        circleX = MapCellPos( xpos, 79 - fobj2[water]->mx );
        circleY = MapCellPos( ypos, fobj2[water]->my );
        SetSpritePosInt( minimap, circleX - subx - 9, circleY - suby - 9 );
        SetSpriteCenter( minimap, 0.0f, 0.0f );
        minimap->MakePacket( 0, 1 );
    }
}
#endif

/*
================
WORLD::DrawCircleOnMiniMap
================
*/
#ifdef NON_MATCHING // 005a2840 DrawCircleOnMiniMap__5WORLDFiiPiPi OPEN: 64 of 261 words, register: the parameters and x, y, temp take other saved registers; one loop-label nop
void WORLD::DrawCircleOnMiniMap( int subx, int suby, int *xpos, int *ypos )
{
    int i;
    int x;
    int y;
    int circleX;
    int circleY;
    int posofs[18] = {
        0, 0, -160, 0, 160, 0, 0, -160, 0, 160,
        -160, -160, 160, -160, -160, 160, 160, 160,
    };
    float pos[4];
    ccEntryObj *temp;

    SetSpriteTexel( minimap, 80, 0 );
    SetSpriteSize( minimap, 16, 16 );
    if ( worldman->fieldMapMode == 1 )
    {
        sceVu0CopyVector( pos, plw.pw->pos );
        x = pos[0] / 300.0f;
        y = pos[1] / 300.0f;
        subx = x - 80;
        suby = 80 - y;
        SetSpriteTexel( minimap, 88, 8 );
        SetSpriteSize( minimap, 4, 4 );
    }
    for ( temp = g_entCtrl->mcHead; temp; temp = temp->next )
    {
        if ( worldman->fieldMapMode == 1 )
        {
            x = 160 - temp->entParam.x * 2;
            y = temp->entParam.y * 2;
            for ( i = 0; i < 9; i++ )
            {
                SetSpritePosInt( minimap, x + subx - 1 + posofs[i * 2], y + suby - 1 + posofs[i * 2 + 1] );
                SetSpriteCenter( minimap, 0.0f, 0.0f );
                if ( temp->destFlag )
                {
                    if ( temp->alpha )
                    {
                        temp->alpha--;
                    }
                    SetSpriteAlpha( minimap, temp->alpha );
                }
                else
                {
                    temp->alpha = 128;
                    SetSpriteAlpha( minimap, temp->alpha );
                }
                minimap->MakePacket( 0, 1 );
            }
        }
        else
        {
            circleX = MapCellPos( xpos, 79 - temp->entParam.x );
            circleY = MapCellPos( ypos, temp->entParam.y );
            SetSpritePosInt( minimap, circleX - subx - 8, circleY - suby - 8 );
            SetSpriteCenter( minimap, 0.0f, 0.0f );
            if ( temp->destFlag )
            {
                if ( temp->alpha )
                {
                    temp->alpha--;
                }
                SetSpriteAlpha( minimap, temp->alpha );
            }
            else
            {
                temp->alpha = 128;
                SetSpriteAlpha( minimap, temp->alpha );
            }
            minimap->MakePacket( 0, 1 );
        }
    }
}
#endif

/*
================
WORLD::DrawDungeonOnMiniMap
================
*/
#ifdef NON_MATCHING // 005a2c60 DrawDungeonOnMiniMap__5WORLDFiiPiPi OPEN: 229 of 322 words, size/frame: retail keeps the loop y on the stack and suby in a saved register, ours spills suby
void WORLD::DrawDungeonOnMiniMap( int subx, int suby, int *xpos, int *ypos )
{
    int circleX;
    int circleY;
    float pos[4];
    int x;
    int y;
    int i;
    int posofs[18] = {
        0, 0, -160, 0, 160, 0, 0, -160, 0, 160,
        -160, -160, 160, -160, -160, 160, 160, 160,
    };

    SetSpriteTexel( minimap, FP_DUNGEON.x, FP_DUNGEON.y );
    SetSpriteSize( minimap, FP_DUNGEON.w, FP_DUNGEON.h );
    if ( worldman->fieldMapMode == 1 )
    {
        sceVu0CopyVector( pos, plw.pw->pos );
        x = pos[0] / 300.0f;
        y = pos[1] / 300.0f;
        subx = x;
        suby = 80 - y;
        x = 160 - dx[0] * 2;
        y = dy[0] * 2;
        for ( i = 0; i < 9; i++ )
        {
            SetSpriteTexel( minimap, FP_DUNGEON.x, FP_DUNGEON.y );
            SetSpriteSize( minimap, FP_DUNGEON.w, FP_DUNGEON.h );
            SetSpritePosInt( minimap, ( circleX = x + ( subx - 80 ) ) - 9 + posofs[i * 2], ( circleY = y + suby ) - 9 + posofs[i * 2 + 1] );
            SetSpriteCenter( minimap, 0.0f, 0.0f );
            SetSpriteAlpha( minimap, 128 );
            minimap->MakePacket( 0, 1 );
            SetSpriteTexel( minimap, 81, 65 );
            SetSpriteSize( minimap, 12, 15 );
            SetSpritePosInt( minimap, circleX - 6 + posofs[i * 2], circleY - 17 + posofs[i * 2 + 1] );
            SetSpriteCenter( minimap, 0.0f, 0.0f );
            minimap->MakePacket( 0, 1 );
        }
    }
    else
    {
        circleX = MapCellPos( xpos, 79 - dx[0] );
        circleY = MapCellPos( ypos, dy[0] );
        SetSpritePosInt( minimap, circleX - subx - FP_DUNGEON.ofsx, circleY - suby - FP_DUNGEON.ofsy );
        SetSpriteCenter( minimap, 0.0f, 0.0f );
        SetSpriteAlpha( minimap, 128 );
        minimap->MakePacket( 0, 1 );
        SetSpriteTexel( minimap, 81, 65 );
        SetSpriteSize( minimap, 12, 15 );
        SetSpritePosInt( minimap, circleX - subx - FP_DUNGEON.ofsx + 3, circleY - suby - FP_DUNGEON.ofsy - 8 );
        SetSpriteCenter( minimap, 0.0f, 0.0f );
        SetSpriteAlpha( minimap, 128 );
        minimap->MakePacket( 0, 1 );
    }
}
#endif

/*
================
WORLD::DrawHeightOnMiniMap
================
*/
#ifdef NON_MATCHING // 005a3170 DrawHeightOnMiniMap__5WORLDFiiPiPif OPEN: 9 of 498 words, register: retail a2, ours a0; exact with the unit in config/helper-regs.tsv
void WORLD::DrawHeightOnMiniMap( int subx, int suby, int *xpos, int *ypos, float rate )
{
    float pos[4];
    float x;
    float y;

    if ( worldman->fieldMapMode == 1 )
    {
        sceVu0CopyVector( pos, plw.pw->pos );
        x = pos[0] / 300.0f;
        y = pos[1] / 300.0f;
        subx = x;
        suby = y;
        suby = 80 - suby;
        SetSpriteTexel( minimap, 0, 0 );
        SetSpriteDrawSize( minimap, 160.0f, 160.0f );
        SetSpriteSrcSize( minimap, 80, 80 );
        SetSpritePosInt( minimap, subx - 80, suby );
        SetSpriteCenter( minimap, 0.0f, 0.0f );
        SetSpriteAlpha( minimap, 112.0f * rate );
        minimap->MakePacket( 0, 1 );
        SetSpriteTexel( minimap, 0, 0 );
        SetSpriteDrawSize( minimap, 160.0f, 160.0f );
        SetSpriteSrcSize( minimap, 80, 80 );
        SetSpritePosInt( minimap, subx - 240, suby );
        SetSpriteCenter( minimap, 0.0f, 0.0f );
        SetSpriteAlpha( minimap, 112.0f * rate );
        minimap->MakePacket( 0, 1 );
        SetSpriteTexel( minimap, 0, 0 );
        SetSpriteDrawSize( minimap, 160.0f, 160.0f );
        SetSpriteSrcSize( minimap, 80, 80 );
        SetSpritePosInt( minimap, subx + 80, suby );
        SetSpriteCenter( minimap, 0.0f, 0.0f );
        SetSpriteAlpha( minimap, 112.0f * rate );
        minimap->MakePacket( 0, 1 );
        SetSpriteTexel( minimap, 0, 0 );
        SetSpriteDrawSize( minimap, 160.0f, 160.0f );
        SetSpriteSrcSize( minimap, 80, 80 );
        SetSpritePosInt( minimap, subx - 80, suby - 160 );
        SetSpriteCenter( minimap, 0.0f, 0.0f );
        SetSpriteAlpha( minimap, 112.0f * rate );
        minimap->MakePacket( 0, 1 );
        SetSpriteTexel( minimap, 0, 0 );
        SetSpriteDrawSize( minimap, 160.0f, 160.0f );
        SetSpriteSrcSize( minimap, 80, 80 );
        SetSpritePosInt( minimap, subx - 80, suby + 160 );
        SetSpriteCenter( minimap, 0.0f, 0.0f );
        SetSpriteAlpha( minimap, 112.0f * rate );
        minimap->MakePacket( 0, 1 );
        SetSpriteTexel( minimap, 0, 0 );
        SetSpriteDrawSize( minimap, 160.0f, 160.0f );
        SetSpriteSrcSize( minimap, 80, 80 );
        SetSpritePosInt( minimap, subx - 240, suby - 160 );
        SetSpriteCenter( minimap, 0.0f, 0.0f );
        SetSpriteAlpha( minimap, 112.0f * rate );
        minimap->MakePacket( 0, 1 );
        SetSpriteTexel( minimap, 0, 0 );
        SetSpriteDrawSize( minimap, 160.0f, 160.0f );
        SetSpriteSrcSize( minimap, 80, 80 );
        SetSpritePosInt( minimap, subx + 80, suby - 160 );
        SetSpriteCenter( minimap, 0.0f, 0.0f );
        SetSpriteAlpha( minimap, 112.0f * rate );
        minimap->MakePacket( 0, 1 );
        SetSpriteTexel( minimap, 0, 0 );
        SetSpriteDrawSize( minimap, 160.0f, 160.0f );
        SetSpriteSrcSize( minimap, 80, 80 );
        SetSpritePosInt( minimap, subx - 240, suby + 160 );
        SetSpriteCenter( minimap, 0.0f, 0.0f );
        SetSpriteAlpha( minimap, 112.0f * rate );
        minimap->MakePacket( 0, 1 );
        SetSpriteTexel( minimap, 0, 0 );
        SetSpriteDrawSize( minimap, 160.0f, 160.0f );
        SetSpriteSrcSize( minimap, 80, 80 );
        SetSpritePosInt( minimap, subx + 80, suby + 160 );
        SetSpriteCenter( minimap, 0.0f, 0.0f );
        SetSpriteAlpha( minimap, 112.0f * rate );
        minimap->MakePacket( 0, 1 );
    }
    else
    {
        SetSpriteTexel( minimap, 0, 0 );
        SetSpriteDrawSize( minimap, 160.0f, 160.0f );
        SetSpriteSrcSize( minimap, 40, 40 );
        SetSpritePosInt( minimap, xpos[0] - subx, ypos[0] - suby );
        SetSpriteCenter( minimap, 0.0f, 0.0f );
        SetSpriteAlpha( minimap, 112.0f * rate );
        minimap->MakePacket( 0, 1 );
        SetSpriteTexel( minimap, 40, 0 );
        SetSpritePosInt( minimap, xpos[1] - subx, ypos[0] - suby );
        minimap->MakePacket( 0, 1 );
        SetSpriteTexel( minimap, 0, 40 );
        SetSpritePosInt( minimap, xpos[0] - subx, ypos[1] - suby );
        minimap->MakePacket( 0, 1 );
        SetSpriteTexel( minimap, 40, 40 );
        SetSpritePosInt( minimap, xpos[1] - subx, ypos[1] - suby );
        minimap->MakePacket( 0, 1 );
    }
}
#endif

static char *mapmsg[2] = { "Overall Map", "Default Map" };

/*
================
WORLD::DrawMiniMap
================
*/
#ifdef NON_MATCHING // 005a3940 DrawMiniMap__5WORLDFv OPEN: 253 of 394 words, size/frame: retail recomputes subx * 2 and (suby - 80) * 2 at every call, ours keeps them in saved registers
void WORLD::DrawMiniMap()
{
    static float r = 0.0f;
    static float alpharate = 0.7f;
    int xpos[2];
    int ypos[2];
    int subx;
    int suby;
    float x;
    float y;
    float direc[4];
    float pos[4];
    int alpha;

    if ( worldman->fieldMapMode == 2 )
    {
        return;
    }
    minimap->transp = worldman->GetMapAlpha();
    minimap2->transp = worldman->GetMapAlpha();
    kanji->transp = worldman->GetMapAlpha();
    SetSpritePos( kanji, 10.0f, 6.0f );
    SetSpriteColor( kanji, 7 );
    if ( worldman->fieldMapMode == 1 )
    {
        kanji->Disp( mapmsg[0], -1, 1.0f, 1.0f );
    }
    else
    {
        kanji->Disp( mapmsg[1], -1, 1.0f, 1.0f );
    }
    ccRotate( r, 0.31415927f );
    alpha = 64.0f * cosf( r );
    alpha += 80;
    if ( alpha > 128 )
    {
        alpha = 128;
    }
    sceVu0CopyVector( direc, plw.pw->dirc );
    sceVu0CopyVector( pos, plw.pw->pos );
    x = pos[0] / 300.0f;
    y = pos[1] / 300.0f;
    subx = x;
    suby = y;
    subx = 80 - subx;
    xpos[0] = -80;
    xpos[1] = 80;
    ypos[0] = -80;
    ypos[1] = 80;
    if ( xpos[0] - subx * 2 >= 0 )
    {
        xpos[1] = -240;
    }
    else if ( xpos[0] - subx * 2 < -159 )
    {
        xpos[0] = 240;
    }
    if ( ypos[0] - ( suby - 80 ) * 2 >= 0 )
    {
        ypos[1] = -240;
    }
    else if ( ypos[0] - ( suby - 80 ) * 2 < -159 )
    {
        ypos[0] = 240;
    }
    DrawHeightOnMiniMap( subx * 2, ( suby - 80 ) * 2, xpos, ypos, alpharate );
    if ( worldman->fieldMapMode == 0 )
    {
        DrawKeyObjectOnMiniMap( subx * 2, ( suby - 80 ) * 2, xpos, ypos, alpharate );
        DrawSubObjectOnMiniMap( subx * 2, ( suby - 80 ) * 2, xpos, ypos, alpharate );
    }
    switch ( worldman->eventAreaNumber )
    {
    case 28:
    case 39:
    case 40:
    case 41:
    case 42:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 78:
    case 79:
    case 80:
    case 81:
    case 82:
    case 109:
    case 110:
    case 111:
    case 112:
    case 113:
        break;
    default:
        DrawDungeonOnMiniMap( subx * 2, ( suby - 80 ) * 2, xpos, ypos );
        break;
    }
    if ( ccCheckFountain() == 1 )
    {
        DrawLakeOnMiniMap( subx * 2, ( suby - 80 ) * 2, xpos, ypos );
    }
    if ( mapFlag )
    {
        DrawCircleOnMiniMap( subx * 2, ( suby - 80 ) * 2, xpos, ypos );
    }
    SetSpriteTexel( minimap2, 0, 80 );
    SetSpriteSrcSize( minimap2, 16, 16 );
    SetSpriteDrawSize( minimap2, 16.0f, 16.0f );
    SetSpritePos( minimap2, 80.0f, 80.0f );
    SetSpriteRot( minimap2, direc[2] );
    SetSpriteCenter( minimap2, -8.0f, -4.0f );
    SetSpriteAlpha( minimap2, alpha );
    minimap2->ctrl |= 0x40;
    minimap2->MakePacketS( 0, 1 );
    ClearSpriteCtrl( minimap2, 0x40 );
    SetSpriteTexel( minimap, 96, 96 );
    SetSpriteDrawSize( minimap, 160.0f, 160.0f );
    SetSpriteSrcSize( minimap, 160, 160 );
    SetSpritePos( minimap, 0.0f, 0.0f );
    SetSpriteCenter( minimap, 0.0f, 0.0f );
    SetSpriteAlpha( minimap, 112 );
    minimap->MakePacket( 0, 1 );
    minimap2->SendPacketS();
    minimap->SendPacketS();
    worldman->SetActiveLayer( 1 );
}
#endif

/*
================
WORLD::WORLD
================
*/
WORLD::WORLD()
{
    WORDPARAM *w0 = worldman->GetWordParamPtr( 0, 0, worldman->A );
    WORDPARAM *w1 = worldman->GetWordParamPtr( 0, 1, worldman->B );
    WORDPARAM *w2 = worldman->GetWordParamPtr( 0, 2, worldman->C );
    isHacked = 2;
    snowfirst = 0;
}

/*
================
WORLD::~WORLD
================
*/
WORLD::~WORLD()
{
    Quit();
}

/*
================
WORLD::Quit
================
*/
void WORLD::Quit()
{
    int i;
    int j;

    delete mirageWall;
    delete field;
    delete minimap;
    delete minimap2;
    delete kanji;
    delete eff2d;
    delete cmnEff;
    if ( worldman->GetWeather() == 2 || worldman->GetWeather() == 3 )
    {
        for ( i = 0; i < 50; i++ )
        {
            delete rain[i].eff;
            delete rain[i].mark;
        }
    }
    if ( worldman->GetWeather() == 3 )
    {
        delete thunder.eff[0];
        delete thunder.eff[1];
        delete thunder.eff[2];
        delete thunder.eff[3];
    }
    for ( i = 0; i < 40; i++ )
    {
        for ( j = 0; j < 40; j++ )
        {
            delete chip[i][j];
            if ( fobj[i][j] )
            {
                delete fobj[i][j];
            }
        }
    }
    for ( i = 0; i < 40; i++ )
    {
        for ( j = 0; j < 40; j++ )
        {
            if ( fcover[i][j] )
            {
                delete fcover[i][j];
            }
        }
    }
    for ( i = 0; i < 200; i++ )
    {
        if ( fobj2[i] )
        {
            delete fobj2[i];
        }
    }
    delete waterSurface;
    delete waterSurface2;
    delete waterSurface3;
    for ( i = 0; i < 5; i++ )
    {
        delete BG[i];
    }
    if ( fieldType == 6 )
    {
        delete BG[5];
    }
    delete tobj;
    delete bird;
    delete worldman->mapLayer;
    delete lgtAnm;
    if ( ( worldman->GetTime() == 2 || isHacked == 3 ) && worldman->GetFieldType() != 9 )
    {
        for ( i = 0; i < 5; i++ )
        {
            delete firefly[i];
        }
    }
    if ( worldman->GetFieldType() == 9 )
    {
        for ( i = 0; i < 15; i++ )
        {
            delete firefly2[i];
        }
    }
    delete lensflare;
    delete texChunk;
    if ( worldman->GetWeather() == 4 || worldman->GetWeather() == 5 )
    {
        for ( i = 0; i < 200; i++ )
        {
            delete snow[i];
        }
    }
    if ( fieldType == 0 )
    {
        for ( i = 0; i < 200; i++ )
        {
            delete snow[i];
        }
    }
}

/*
================
CalcObjectVertexColor
================
*/
#ifdef NON_MATCHING // 005a4560 CalcObjectVertexColor__FPfP8ccStreamP5ccObjP14ccDistantLight OPEN: 39 of 183 words, register/schedule: retail computes light->color (t0) before Lambert's other arguments, and one nop differs after the loop
void CalcObjectVertexColor( float *amb, ccStream *, ccObj *obj, ccDistantLight *light )
{
    float n[4];
    float color[4];
    float direc[4];
    int i;
    ccModelDmaVertex *vertexData;
    ccModelDmaNormal *normalData;
    ccModelDmaColor *colorData;
    ccMmat *mmat;
    ccModel *model = obj->model;

    if ( model )
    {
        light->GetDirc( direc );
        for ( mmat = model->mmat; mmat < model->mmat + model->mmatNum; mmat++ )
        {
            colorData = mmat->colorData;
            normalData = mmat->normalData;
            vertexData = mmat->vertexData;
            if ( !( model->type & 6 ) )
            {
                for ( i = 0; i < mmat->vertexNum; i++ )
                {
                    n[0] = normalData->x / 64.0f;
                    n[1] = normalData->y / 64.0f;
                    n[2] = normalData->z / 64.0f;
                    if ( n[0] == 0.0f && n[1] == 0.0f && n[2] == 1.0f )
                    {
                        color[0] = 0.0f;
                    }
                    color[0] = (unsigned int)colorData->r;
                    color[1] = (unsigned int)colorData->g;
                    color[2] = (unsigned int)colorData->b;
                    Lambert( light->dirc, n, color, amb, light->color );
                    colorData->r = (int)color[0];
                    colorData->g = (int)color[1];
                    colorData->b = (int)color[2];
                    colorData++;
                    normalData++;
                    vertexData++;
                }
            }
        }
    }
}
#endif

/*
================
WORLD::SetRainEffect
================
*/
void WORLD::SetRainEffect()
{
    int i;
    int j;

    for ( i = 0; i < 50; i++ )
    {
        j = fieldrand( 4000 ) / 1000;
        switch ( j )
        {
        case 0:
            if ( worldman->GetWeather() == 2 )
            {
                rain[i].eff = new ccEff( (ccEffChunk *)effccs->GetChunk( "EFF_sfp8rai1" ), 1 );
            }
            else
            {
                rain[i].eff = new ccEff( (ccEffChunk *)effccs->GetChunk( "EFF_sfp8rai7" ), 1 );
            }
            break;
        case 1:
            if ( worldman->GetWeather() == 2 )
            {
                rain[i].eff = new ccEff( (ccEffChunk *)effccs->GetChunk( "EFF_sfp8rai2" ), 1 );
            }
            else
            {
                rain[i].eff = new ccEff( (ccEffChunk *)effccs->GetChunk( "EFF_sfp8rai8" ), 1 );
            }
            break;
        case 2:
            if ( worldman->GetWeather() == 2 )
            {
                rain[i].eff = new ccEff( (ccEffChunk *)effccs->GetChunk( "EFF_sfp8rai3" ), 1 );
            }
            else
            {
                rain[i].eff = new ccEff( (ccEffChunk *)effccs->GetChunk( "EFF_sfp8rai9" ), 1 );
            }
            break;
        case 3:
            if ( worldman->GetWeather() == 2 )
            {
                rain[i].eff = new ccEff( (ccEffChunk *)effccs->GetChunk( "EFF_sfp8rai4" ), 1 );
            }
            else
            {
                rain[i].eff = new ccEff( (ccEffChunk *)effccs->GetChunk( "EFF_sfp8rai10" ), 1 );
            }
            break;
        }
        rain[i].mark = new ccEff( (ccEffChunk *)effccs->GetChunk( "EFF_sfp8rai6" ), 1 );
        rain[i].state = 0;
        rain[i].anum = fieldrand( 20 );
        rain[i].flag = 0;
    }
}

// invented name: gives an object's model another texture
static inline void ChangeObjTex( ccObj *obj, ccTexChunk *texChunk )
{
    if ( obj->model )
    {
        obj->model->ChangeTex( texChunk, (ccTexChunk *)0 );
    }
}

// invented name: colours a field model's vertices from the light, through a
// throwaway clump
static inline void SetClumpColor( ccStream *ccs, char *name, float *ambient,
    ccDistantLight *light )
{
    int i;
    ccClump *clump = new ccClump( (ccClumpChunk *)ccs->GetChunkAdrsF( name, 0 ) );

    for ( i = 0; i < clump->objNum; i++ )
    {
        CalcObjectVertexColor( ambient, ccs, (ccObj *)clump->objTbl[i], light );
    }
    delete clump;
}

/*
================
WORLD::Init
================
*/
#ifdef NON_MATCHING // 005a4cd0 Init__5WORLDFv OPEN: 1763 of 1886 words, register/schedule, size differs: float-constant load order at ccView::SetFrame and the two SetFog calls, and a nop retail has at two places
void WORLD::Init()
{
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    ccTexChunk *texc;
    ccDistantLight *light;
    unsigned int fogcolor;
    int b;
    int g;
    int r;
    ccObj *obj;
    int j;
    int i;

    texChunk = 0;
    fireNum = 0;
    field = new FIELD;
    fieldType = worldman->GetFieldType();
    bgNum = worldman->GetBG();
    dungeonNum = 0;
    KeyObjNum = 0;
    mountNum = 0;
    flag = 0;
    ofs_x = 0.0f;
    ofs_y = 0.0f;
    mapFlag = 0;
    worldman->mapLayer = new ccLayer( 50, 0 );
    worldman->mapLayer->SetViewFrame( 340.0f, 28.0f, 160.0f, 160.0f );
    minimap = new ccMask( 512, 64 );
    SetSpriteLayer( minimap, worldman->mapLayer );
    if ( isHacked == 2 )
    {
        minimap->SetTex( fieldccs[fieldType], fieldminimap[fieldType], 1 );
    }
    else
    {
        minimap->SetTex( fieldccs2[fieldType], fieldminimap[fieldType], 1 );
    }
    minimap2 = new ccMask( 16, 16 );
    SetSpriteLayer( minimap2, worldman->mapLayer );
    minimap2->SetTex( "xallow0", "TEX_xallow0", 1 );
    eff2d = new ccMask( 64, 64 );
    SetSpriteLayer( eff2d, worldman->effLayer );
    eff2d->SetTex( "field_eff", "TEX_sfsmo1", 1 );
    kanji = ccInitKanji( 16, 0 );
    kanji->ctrl |= 0x10;
    SetSpriteLayer( kanji, worldman->mapLayer );
    if ( isHacked == 2 )
    {
        ccs = ccStream::GetCCSAdrs( fieldccs[fieldType] );
    }
    else
    {
        ccs = ccStream::GetCCSAdrs( fieldccs2[fieldType] );
    }
    if ( game->server == 0 || game->server == 1 || game->server == 2 || game->server == 3 || game->server == 4 )
    {
        tccs = ccStream::GetCCSAdrs( tobjCCS[game->server] );
    }
    else
    {
        tccs = 0;
    }
    effccs = ccStream::GetCCSAdrs( "field_eff" );
    lensflare = new LENSFLARE( effccs );
    for ( i = 0; i < 50; i++ )
    {
        rain[i].eff = 0;
        rain[i].mark = 0;
    }
    thunder.eff[0] = 0;
    thunder.eff[1] = 0;
    thunder.eff[2] = 0;
    thunder.eff[3] = 0;
    field->SetCCS( ccs );
    for ( i = 0; i < 40; i++ )
    {
        for ( j = 0; j < 40; j++ )
        {
            fobj[i][j] = 0;
            chip[i][j] = 0;
        }
    }
    for ( i = 0; i < 40; i++ )
    {
        for ( j = 0; j < 40; j++ )
        {
            fcover[i][j] = 0;
        }
    }
    for ( i = 0; i < 200; i++ )
    {
        fobj2[i] = 0;
    }
    waterSurface = 0;
    waterSurface2 = 0;
    waterSurface3 = 0;
    for ( i = 0; i < 5; i++ )
    {
        BG[i] = 0;
    }
    if ( isHacked == 2 )
    {
        backccs[fieldType][4] = bgNum + '1';
        bgccs = ccStream::GetCCSAdrs( backccs[fieldType] );
    }
    else
    {
        backccs2[fieldType][6] = bgNum + '1';
        bgccs = ccStream::GetCCSAdrs( backccs2[fieldType] );
    }
    if ( isHacked == 2 )
    {
        BG[0] = new ccClump( (ccClumpChunk *)bgccs->GetChunkAdrsF( BGTBL[fieldType].p[bgNum].clumpname0, 0 ) );
        BG[1] = new ccClump( (ccClumpChunk *)bgccs->GetChunkAdrsF( BGTBL[fieldType].p[bgNum].clumpname1, 0 ) );
        BG[2] = new ccClump( (ccClumpChunk *)bgccs->GetChunkAdrsF( BGTBL[fieldType].p[bgNum].clumpname2, 0 ) );
        BG[3] = new ccClump( (ccClumpChunk *)bgccs->GetChunkAdrsF( BGTBL[fieldType].p[bgNum].clumpname3, 0 ) );
        BG[0]->SetFogSw( 0 );
        BG[1]->SetFogSw( 0 );
        BG[2]->SetFogSw( 0 );
        BG[3]->SetFogSw( 0 );
        r = (int)BGTBL[fieldType].p[bgNum].fr;
        g = (int)BGTBL[fieldType].p[bgNum].fg;
        b = (int)BGTBL[fieldType].p[bgNum].fb;
    }
    else
    {
        BG[0] = new ccClump( (ccClumpChunk *)bgccs->GetChunkAdrsF( BGTBL2[fieldType].p[bgNum].p, 0 ) );
        BG[1] = new ccClump( (ccClumpChunk *)bgccs->GetChunkAdrsF( BGTBL2[fieldType].p[bgNum].clumpname0, 0 ) );
        BG[2] = new ccClump( (ccClumpChunk *)bgccs->GetChunkAdrsF( BGTBL2[fieldType].p[bgNum].clumpname1, 0 ) );
        BG[3] = new ccClump( (ccClumpChunk *)bgccs->GetChunkAdrsF( BGTBL2[fieldType].p[bgNum].clumpname2, 0 ) );
        BG[4] = new ccClump( (ccClumpChunk *)bgccs->GetChunkAdrsF( BGTBL2[fieldType].p[bgNum].clumpname3, 0 ) );
        BG[0]->SetFogSw( 0 );
        BG[1]->SetFogSw( 0 );
        BG[2]->SetFogSw( 0 );
        BG[3]->SetFogSw( 0 );
        BG[4]->SetFogSw( 0 );
        r = (int)BGTBL2[fieldType].p[bgNum].fr;
        g = (int)BGTBL2[fieldType].p[bgNum].fg;
        b = (int)BGTBL2[fieldType].p[bgNum].fb;
    }
    if ( fieldType == 6 )
    {
        char *aur_name[6] = { "CMP_sfh7aur1", "CMP_sfh7aur2", "CMP_sfh7aur3",
            "CMP_sfh7aur4", "CMP_sfh7aur5", "CMP_sfh7aur6" };

        BG[5] = new ccClump( (ccClumpChunk *)bgccs->GetChunkAdrsF( aur_name[bgNum], 0 ) );
        BG[5]->SetFogSw( 0 );
    }
    float ambient[4];

    fogcolor = r | ( ( b << 16 ) | ( g << 8 ) );
    if ( isHacked == 2 )
    {
        cc3d->SetFog( BGTBL[fieldType].p[bgNum].near, BGTBL[fieldType].p[bgNum].far, 0.0f,
            BGTBL[fieldType].p[bgNum].per, fogcolor );
    }
    else
    {
        cc3d->SetFog( BGTBL2[fieldType].p[bgNum].near, BGTBL2[fieldType].p[bgNum].far, 0.0f,
            BGTBL2[fieldType].p[bgNum].per, fogcolor );
    }
    ccSetBGColor( ccSys, fogcolor & 0xffffff );
    lgtAnm = new ccAnm;
    lgtAnm->SetLightEnv( (ccAnmOption)1 );
    if ( isHacked == 2 )
    {
        lgtAnm->SetAnm( (ccAnmChunk *)bgccs->GetChunkAdrsF( BGTBL[fieldType].p[bgNum].anmname, 0 ), 0 );
        lgtAnm->Animate();
        light = (ccDistantLight *)lgtAnm->GetSubstAdrsF( BGTBL[fieldType].p[bgNum].lgname, 0 );
    }
    else
    {
        lgtAnm->SetAnm( (ccAnmChunk *)bgccs->GetChunkAdrsF( BGTBL2[fieldType].p[bgNum].anmname, 0 ), 0 );
        lgtAnm->Animate();
        light = (ccDistantLight *)lgtAnm->GetSubstAdrsF( BGTBL2[fieldType].p[bgNum].lgname, 0 );
    }
    lgtAnm->GetAmbient( ambient );
    cc3d->lightGrp.AddGrp( light );
    cc3d->SetAmbient( ambient );
    worldman->SetLightDirection( light );
    for ( i = 0; i < EnterObjTABLE[fieldType].num; i++ )
    {
        SetClumpColor( ccs, EnterObjTABLE[fieldType].p[i].clumpname, ambient, light );
    }
    for ( i = 0; i < BaseObjTABLE[fieldType].num; i++ )
    {
        SetClumpColor( ccs, BaseObjTABLE[fieldType].p[i].clumpname, ambient, light );
    }
    for ( i = 0; i < SubObjTABLE[fieldType].num; i++ )
    {
        SetClumpColor( ccs, SubObjTABLE[fieldType].p[i].clumpname, ambient, light );
    }
    for ( i = 0; i < KeyObjTABLE[fieldType].num; i++ )
    {
        SetClumpColor( ccs, KeyObjTABLE[fieldType].p[i].clumpname, ambient, light );
    }
    for ( i = 0; i < TreeObjTABLE[fieldType].num; i++ )
    {
        SetClumpColor( ccs, TreeObjTABLE[fieldType].p[i].clumpname, ambient, light );
    }
    if ( fieldType == 10 || fieldType == 2 || fieldType == 3 || fieldType == 9 || fieldType == 8 )
    {
        for ( i = 0; i < LakeObjTABLE[fieldType].num; i++ )
        {
            SetClumpColor( ccs, LakeObjTABLE[fieldType].p[i].clumpname, ambient, light );
        }
    }
    switch ( fieldType )
    {
    case 2:
        for ( i = 0; i < sizeof( field_c_etcObj ) / sizeof( char * ); i++ )
        {
            SetClumpColor( ccs, field_c_etcObj[i], ambient, light );
        }
        break;
    case 7:
        for ( i = 0; i < sizeof( field_i_etcObj ) / sizeof( char * ); i++ )
        {
            SetClumpColor( ccs, field_i_etcObj[i], ambient, light );
        }
        break;
    }
    for ( i = 0; i < 40; i++ )
    {
        for ( j = 0; j < 40; j++ )
        {
            chip[i][j] = new FIELD_MESH;
            chip[i][j]->SetParent( field );
        }
    }
    bgTexGrp = (ccBltGrpChunk *)bgccs->GetChunkAdrsF( "BLT_bg", 0 );
    objTexGrp = (ccBltGrpChunk *)ccs->GetChunkAdrsF( "BLT_obj", 0 );
    objTexGrp2 = (ccBltGrpChunk *)ccs->GetChunkAdrsF( "BLT_obj2", 0 );
    floorTexGrp = (ccBltGrpChunk *)ccs->GetChunkAdrsF( "BLT_floor", 0 );
    for ( i = 0; i < 200; i++ )
    {
        snow[i] = 0;
    }
    if ( worldman->GetWeather() == 4 || worldman->GetWeather() == 5 )
    {
        if ( worldman->GetWeather() == 5 )
        {
            for ( i = 0; i < 200; i++ )
            {
                snow[i] = new SNOW( ccs, 1 );
            }
        }
        else
        {
            for ( i = 0; i < 100; i++ )
            {
                snow[i] = new SNOW( ccs, 0 );
            }
        }
    }
    if ( fieldType == 0 )
    {
        for ( i = 0; i < 16; i++ )
        {
            snow[i] = new SNOW( ccs, 2 );
        }
    }
    if ( fieldType == 2 || fieldType == 3 || fieldType == 5 || fieldType == 6 )
    {
        smokeSleepTime = fieldrand( 300 );
        smokeSleepTime += 150;
        for ( i = 0; i < 5; i++ )
        {
            SetSmoke2d( i );
        }
    }
    tobj = 0;
    bird = 0;
    particle = ccStream::GetCCSAdrs( "particle" );
    cmnEff = 0;
    cmnEff = new ccEff( (ccEffChunk *)particle->GetChunkAdrsF( "EFF_x001", 0 ), 1 );
    switch ( fieldType )
    {
    case 0:
        DrawSteam( 0 );
        break;
    }
    if ( worldman->GetFieldType() == 0 || worldman->GetFieldType() == 1
        || worldman->GetFieldType() == 2 || worldman->GetFieldType() == 3 )
    {
        mirage = ccStream::GetCCSAdrs( "sfzair1" );
        mirageWall = new ccAnm;
        mirageWall->SetAnm( (ccAnmChunk *)mirage->GetChunkAdrsF( "ANM_sfzair1a", 0 ), 0 );
        mirageWall->SetFogSw( 0 );
        obj = (ccObj *)mirageWall->GetSubstAdrsF( "OBJ_sfzair00", 0 );
        obj->Duplicate( 8200 );
        desc.flag = 80;
        desc.psm = 0;
        desc.tw = 7;
        desc.th = 7;
        desc.aref = 112;
        desc.mipmap = 0;
        desc.pos[0].x = 896;
        desc.pos[0].y = 0;
        texc = new ccTexChunk( &nullTexIndex, &nullClutIndex, &desc );
        texChunk = texc;
        ChangeObjTex( obj, texChunk );
    }
    else
    {
        mirage = 0;
        mirageWall = 0;
    }
}
#endif

/*
================
WORLD::SetSmoke2d
================
*/
void WORLD::SetSmoke2d( int i )
{
    smoke2d[i].x = fieldrand( 512 );
    smoke2d[i].x = -smoke2d[i].x;
    smoke2d[i].y = fieldrand( 384 );
    smoke2d[i].speedX = fieldrand( 20 );
    smoke2d[i].speedX += 20;
    smoke2d[i].speedY = fieldrand( 20 );
    smoke2d[i].speedY -= 10;
}

/*
================
WORLD::MakeHill
================
*/
#ifdef NON_MATCHING // 005a6b00 MakeHill__5WORLDFi OPEN: 133 of 165 words, size/frame: retail recomputes x / 2 * 2 inside the fill loop instead of keeping it from the CheckMount arguments
int WORLD::MakeHill( int size )
{
    int cnt = 0;
    FRACTAL2 *fractal = new FRACTAL2( size );
    int x;
    int y;
    int i;
    int j;

    fractal->Generate();
    while ( 1 )
    {
        x = fieldrand( 80 - size );
        y = fieldrand( 80 - size );
        if ( field->CheckMount( x / 2 * 2 / 2, y / 2 * 2 / 2,
                                x / 2 * 2 / 2 + size / 2, y / 2 * 2 / 2 + size / 2 ) == 0 )
        {
            break;
        }
        if ( ++cnt == 100 )
        {
            delete fractal;
            return 0;
        }
    }
    for ( i = 0; i < size; i++ )
    {
        for ( j = 0; j < size; j++ )
        {
            field->SetHeight( i + x / 2 * 2, j + y / 2 * 2, fractal->getHeight( i, j ) );
            field->mnt[x / 2 * 2 / 2 + i / 2][y / 2 * 2 / 2 + j / 2] = 1;
        }
    }
    delete fractal;
    return 1;
}
#endif

/*
================
WORLD::Generate
================
*/
#ifdef NON_MATCHING // 005a6da0 Generate__5WORLDFv OPEN: 599 of 1106 words, size differs: retail builds the first thunder prim mask in 64 bits (8 words, later rows shifted) and takes the address of flyPos[2] before fieldrand
void WORLD::Generate()
{
    float pos[4] = { 24000.0f, 24000.0f, 0.0f, 1.0f };
    float startPos[4];
    float ambient[4];
    float dirc[4];
    float flyPos[4];
    float dist;
    float h;
    float percent;
    ccTexChunk *texc;
    ccTexChunk *tex;
    unsigned char *texp;
    ccObj *obj;
    int flag;
    int large;
    int small;
    int cnt;
    int size;
    int k;
    int j;
    int i;

    water = 0;
    field->MakeField( 0 );
    if ( game->field )
    {
        for ( j = -1; j < 2; j++ )
        {
            for ( i = -1; i < 2; i++ )
            {
                field->check[20 + i][20 + j] = 1;
                field->mnt[20 + i][20 + j] = 1;
            }
        }
        field->Flat( 20, 20, 3, 3 );
        field->CalcWorldMeshPosition( pos, 20, 20 );
        worldman->SetStartPos( pos );
    }
    switch ( worldman->wordparam->ground )
    {
    case 0:
        small = 3;
        large = 1;
        break;
    case 1:
        small = 5;
        large = 1;
        break;
    case 2:
        small = 8;
        large = 1;
        break;
    }
    while ( large )
    {
        if ( MakeHill( fieldrand( 10 ) + 20 ) == 1 )
        {
            large--;
        }
    }
    while ( small )
    {
        if ( MakeHill( fieldrand( 10 ) + 10 ) == 1 )
        {
            small--;
        }
    }
    cc3d->GetAmbient( ambient );
    for ( i = 0; i < 40; i++ )
    {
        for ( j = 0; j < 40; j++ )
        {
            chip[i][j]->SetClump( ccs, BaseMeshName[fieldType].p[0] );
        }
    }
    switch ( worldman->eventAreaNumber )
    {
    case 28:
    case 39:
    case 40:
    case 41:
    case 42:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 78:
    case 79:
    case 80:
    case 81:
    case 82:
    case 109:
    case 110:
    case 111:
    case 112:
    case 113:
        break;
    default:
        SetDungeonEnter( 0, &EnterObjTABLE[fieldType] );
        break;
    }
    if ( fieldType == 10 || fieldType == 2 || fieldType == 3 || fieldType == 9 || fieldType == 8 )
    {
        SetLake( &LakeObjTABLE[fieldType] );
    }
    maxKeyObj = 20;
    maxBaseObj = 35;
    maxSubObj = 30;
    maxTreeObj = 35;
    if ( fieldType == 7 )
    {
        maxKeyObj /= 2;
        maxBaseObj /= 3;
        maxTreeObj /= 2;
    }
    if ( fieldType == 1 )
    {
        maxTreeObj /= 6;
    }
    percent = 1.0f;
    switch ( worldman->wordparam->object )
    {
    case 0:
        percent = 0.8f;
        break;
    case 1:
        percent = 0.9f;
        break;
    }
    maxKeyObj = (int)( maxKeyObj * percent );
    maxSubObj = (int)( maxSubObj * percent );
    maxBaseObj = (int)( maxBaseObj * percent );
    maxTreeObj = (int)( maxTreeObj * percent );
    field->InitQuad();
    SetKeyObject( &KeyObjTABLE[fieldType], maxKeyObj );
    SetSubObject( &SubObjTABLE[fieldType], maxSubObj );
    SetBaseObject( &BaseObjTABLE[fieldType], maxBaseObj );
    if ( fieldType != 1 )
    {
        SetTreeObject( &TreeObjTABLE[fieldType], maxTreeObj );
    }
    else
    {
        SetTreeObject_B( &TreeObjTABLE[fieldType], maxTreeObj );
    }
    field->InitQuad();
    if ( isHacked == 2 )
    {
        field->CalcVertexColor( ambient, (ccDistantLight *)lgtAnm->GetSubstAdrsF(
            BGTBL[fieldType].p[bgNum].lgname, 0 ) );
    }
    else
    {
        field->CalcVertexColor( ambient, (ccDistantLight *)lgtAnm->GetSubstAdrsF(
            BGTBL2[fieldType].p[bgNum].lgname, 0 ) );
    }
    SetCover();
    for ( ;; )
    {
        for ( j = 0; j < 40; j++ )
        {
            for ( i = 0; i < 40; i++ )
            {
                if ( field->check[i][j] == 0 && field->check[i + 1][j] == 0 && field->check[i][j + 1] == 0
                    && field->check[i + 1][j + 1] == 0 && fieldrand( 100 ) > 95 )
                {
                    field->CalcWorldMeshPosition( startPos, i, j );
                    flag = worldman->IsProtectArea();
                    if ( !flag )
                    {
                        goto found;
                    }
                    dist = ccGetDist( startPos, worldman->dungeonPos[0] );
                    if ( !( dist <= 7000.0f ) )
                    {
                        goto found;
                    }
                }
            }
        }
    }
    found:
    if ( game->field )
    {
        field->CalcWorldMeshPosition( startPos, 20, 20 );
    }
    worldman->SetStartPos( startPos );
    if ( ( game->server == 0 || game->server == 1 || game->server == 2 || game->server == 3
        || game->server == 4 ) && fieldrand( 100 ) > 85 )
    {
        tobj = new TOBJ;
        tobj->Init( tccs, tobjAnm[game->server], game->server );
    }
    if ( worldman->GetWeather() == 2 || worldman->GetWeather() == 3 )
    {
        SetRainEffect();
    }
    if ( worldman->GetWeather() == 3 )
    {
        thunder.cnt = 0;
        thunder.eff[0] = new ccEff( (ccEffChunk *)effccs->GetChunkAdrsF( "EFF_sfp8thu1", 0 ), 1 );
        thunder.eff[0]->prim = thunder.eff[0]->prim & ~0x20u;
        thunder.eff[1] = new ccEff( (ccEffChunk *)effccs->GetChunkAdrsF( "EFF_sfp8thu2", 0 ), 1 );
        thunder.eff[1]->prim = thunder.eff[1]->prim & ~0x20u;
        thunder.eff[2] = new ccEff( (ccEffChunk *)effccs->GetChunkAdrsF( "EFF_sfp8thu3", 0 ), 1 );
        thunder.eff[2]->prim = thunder.eff[2]->prim & ~0x20u;
        thunder.eff[3] = new ccEff( (ccEffChunk *)effccs->GetChunkAdrsF( "EFF_sfp8thu4", 0 ), 1 );
        thunder.eff[3]->prim = thunder.eff[3]->prim & ~0x20u;
    }
    if ( worldman->GetTime() == 2 || isHacked == 3 )
    {
        if ( worldman->GetFieldType() != 9 )
        {
            for ( i = 0; i < 5; i++ )
            {
                firefly[i] = new FIREFLY;
                flag = 1;
                while ( flag )
                {
                    pos[0] = fieldrand( worldman->maxx );
                    pos[1] = fieldrand( worldman->maxy );
                    pos[2] = GetHeight( pos[0], pos[1] );
                    firefly[i]->SetBasePosition( pos );
                    if ( isHacked == 3 )
                    {
                        firefly[i]->Init( effccs, 600 );
                    }
                    else
                    {
                        firefly[i]->Init( effccs, "EFF_sfpfir_1", "EFF_sfpfir_2", 300 );
                    }
                    flag = 0;
                }
            }
        }
    }
    if ( worldman->GetFieldType() == 9 )
    {
        for ( i = 0; i < 15; i++ )
        {
            cnt = fieldrand( 2000 ) - 1000;
            dirc[0] = cnt / 1000.0f;
            cnt = fieldrand( 2000 ) - 1000;
            dirc[1] = cnt / 1000.0f;
            cnt = fieldrand( 2000 ) - 1000;
            dirc[2] = cnt / 1000.0f;
            sceVu0CopyVector( flyPos, startPos );
            flyPos[2] += fieldrand( 300 );
            firefly2[i] = new FIREFLY2;
            firefly2[i]->Init( effccs, "EFF_sfzfir1" );
            firefly2[i]->SetDirc( dirc );
            firefly2[i]->SetBasePosition( flyPos );
        }
    }
    tex = (ccTexChunk *)ccs->GetChunkAdrsF( fieldminimap[fieldType], 0 );
    texp = tex->bltData ? (unsigned char *)tex->bltData->dataAdrs : 0;
    for ( j = 0; j < 80; j++ )
    {
        k = 79;
        for ( i = 0; i < 80; i++ )
        {
            h = field->GetHeight( i, j );
            h *= 0.12402344f;
            texp[( 255 - j ) * 256 + k] = (char)(unsigned int)h + 128;
            k--;
        }
    }
    if ( fieldType == 10 && worldman->GetTime() != 2 && worldman->GetWeather() != 2
        && worldman->GetWeather() != 3 )
    {
        bird = new BIRD;
        bird->Init( effccs, "CMP_sfp8how1", 0 );
        bird->SetPos( worldman->dungeonPos[0][0], worldman->dungeonPos[0][1] );
    }
    desc.flag = 80;
    desc.psm = 0;
    desc.tw = 7;
    desc.th = 7;
    desc.aref = 112;
    desc.mipmap = 0;
    desc.pos[0].x = 896;
    desc.pos[0].y = 0;
    if ( !texChunk )
    {
        texc = new ccTexChunk( &nullTexIndex, &nullClutIndex, &desc );
        texChunk = texc;
    }
    if ( waterSurface2 )
    {
        obj = (ccObj *)waterSurface2->GetSubstAdrsF( "OBJ_water00", 0 );
        obj->Duplicate( 8200 );
        ChangeObjTex( obj, texChunk );
        obj = (ccObj *)waterSurface3->GetSubstAdrsF( "OBJ_water00", 0 );
        obj->Duplicate( 8192 );
    }
}
#endif

// invented names: the two steps of the sky's texture scroll (WORLD::DrawBG). Retail converts both offsets and
// promotes them before it tests the object's model, which takes two helpers
static inline void ObjSetUV( ccObj *obj, int u, int v, int mask )
{
    if ( obj->model )
    {
        obj->model->SetUV( u, v, 0, mask );
    }
}

static inline void SetObjUV( ccObj *obj, float u, float v, int mask )
{
    unsigned short cu = ccFtoI12( u );
    unsigned short cv = ccFtoI12( v );

    ObjSetUV( obj, cu, cv, mask );
}

/*
================
WORLD::DrawBG
================
*/
#ifdef NON_MATCHING // 005a7ef0 DrawBG__5WORLDFv OPEN: 9 of 266 words, register: retail loads v into v1 and keeps the sky object in v0; ours loads v into a0 and the object in v1
void WORLD::DrawBG()
{
    static float v = 0.0f;
    static float v2 = 1.0f;
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    static float rot2[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    static float rot3[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    ccMaterial *mat;

    BGPos[0] = ofs_x;
    BGPos[1] = ofs_y;
    BGPos[2] = 0.0f;
    if ( isHacked == 2 )
    {
        mat = (ccMaterial *)bgccs->GetSubstAdrsF( BgMatName[fieldType].p[bgNum], 0 );
        mat->v = ccFtoI12( v ) - mat->chunk->cropV;
        v += 0.003f;
        if ( v > 1.0f )
        {
            v -= 1.0f;
        }
    }
    else
    {
        rot2[2] += 0.001f;
        if ( rot2[2] > 3.14f )
        {
            rot2[2] = -3.14f;
        }
        rot3[2] -= 0.001f;
        if ( rot3[2] < -3.14f )
        {
            rot3[2] = 3.14f;
        }
        mat = (ccMaterial *)bgccs->GetSubstAdrsF( BgMatName2[fieldType].p[bgNum], 0 );
        mat->v = ccFtoI12( v ) - mat->chunk->cropV;
        ccLayer::active = worldman->bgLayer[4];
        BG[4]->SetMatrix_PosRotZYX( BGPos, rot );
        BG[4]->Draw();
        v -= 0.003f;
        if ( v < 0.0f )
        {
            v += 1.0f;
        }
    }
    ccLayer::active = worldman->bgLayer[0];
    BG[0]->SetMatrix_PosRotZYX( BGPos, rot );
    BG[0]->Draw();
    ccLayer::active = worldman->bgLayer[1];
    BG[1]->SetMatrix_PosRotZYX( BGPos, rot );
    BG[1]->Draw();
    ccLayer::active = worldman->bgLayer[2];
    BG[2]->SetMatrix_PosRotZYX( BGPos, rot2 );
    BG[2]->Draw();
    if ( fieldType == 6 )
    {
        SetObjUV( (ccObj *)BG[5]->objTbl[0], v, 0.0f, 2 );
        BG[5]->SetMatrix_PosRotZYX( BGPos, rot3 );
        BG[5]->Draw();
    }
    ccLayer::active = worldman->bgLayer[3];
    BG[3]->SetMatrix_PosRotZYX( BGPos, rot3 );
    BG[3]->Draw();
    ccLayer::active = worldman->bgLayer[0];
}
#endif

/*
================
WORLD::DrawObject
================
*/
void WORLD::DrawObject()
{
    int i;
    int j;
    int x = (int)( ofs_x / 1200.0f );
    int y = (int)( ofs_y / 1200.0f );
    int k;
    int l;

    for ( i = 0; i < KeyObjNum; i++ )
    {
        if ( fobj2[i]->type != 0 && fobj2[i]->type != 1 && fobj2[i]->type != 6 )
        {
            fobj2[i]->Draw();
        }
    }
    for ( i = x - 6; i < x + 6; i++ )
    {
        for ( j = y - 6; j < y + 6; j++ )
        {
            k = i;
            if ( i >= 40 )
            {
                k = i - 40;
            }
            else if ( i < 0 )
            {
                k = i + 40;
            }
            l = j;
            if ( j >= 40 )
            {
                l = j - 40;
            }
            else if ( j < 0 )
            {
                l = j + 40;
            }
            if ( fobj[k][l] )
            {
                if ( fobj[k][l]->clump )
                {
                    fobj[k][l]->clump->HitDisable();
                }
                else
                {
                    fobj[k][l]->anm->HitDisable();
                }
            }
            if ( fobj[chip[k][l]->mx][chip[k][l]->my] )
            {
                fobj[chip[k][l]->mx][chip[k][l]->my]->Draw( chip[k][l]->wp );
            }
        }
    }
}

/*
================
WORLD::DrawMesh
================
*/
#ifdef NON_MATCHING // 005a8570 DrawMesh__5WORLDFv OPEN: 14 of 188 words, register: fobj2[i] is kept in a2 in the first loop and the second loop holds k in v1, l in a0
void WORLD::DrawMesh()
{
    int i;
    int j;
    int x;
    int y;
    int k;
    int l;
    float lp[4];

    for ( i = 0; i < KeyObjNum; i++ )
    {
        if ( fobj2[i]->type == 6 )
        {
            fobj2[i]->Draw();
        }
    }
    x = (int)( ofs_x / 1200.0f );
    y = (int)( ofs_y / 1200.0f );
    for ( i = x - 6; i < x + 6; i++ )
    {
        for ( j = y - 6; j < y + 6; j++ )
        {
            k = i;
            if ( i >= 40 )
            {
                k = i - 40;
            }
            else if ( i < 0 )
            {
                k = i + 40;
            }
            l = j;
            if ( j >= 40 )
            {
                l = j - 40;
            }
            else if ( j < 0 )
            {
                l = j + 40;
            }
            chip[k][l]->draw();
        }
    }
    for ( i = x - 6; i < x + 6; i++ )
    {
        for ( j = y - 6; j < y + 6; j++ )
        {
            k = i;
            if ( i >= 40 )
            {
                k = i - 40;
            }
            else if ( i < 0 )
            {
                k = i + 40;
            }
            l = j;
            if ( j >= 40 )
            {
                l = j - 40;
            }
            else if ( j < 0 )
            {
                l = j + 40;
            }
            if ( fcover[chip[k][l]->mx][chip[k][l]->my] )
            {
                sceVu0AddVector( lp, fcover[chip[k][l]->mx][chip[k][l]->my]->pos, chip[k][l]->wp );
                fcover[chip[k][l]->mx][chip[k][l]->my]->Draw( lp );
            }
        }
    }
}
#endif

/*
================
WORLD::DrawRain
================
*/
#ifdef NON_MATCHING // 005a8860 DrawRain__5WORLDFv OPEN: 101 of 440 words, register/schedule: order of the EntryFlash float arguments (retail loads 512.0f before copying 0.0f to the second argument) and one nop
void WORLD::DrawRain()
{
    static int tcnt = fieldrand( 60 ) + 60;
    static int tcnt2 = 750;
    static int secnt = 0;
    static int seflag = 0;
    int x;
    int y;
    int i;
    float wp[4];
    float cpos[4];
    float tmp[4];
    float m[4][4];
    float crot[4];
    float r;

    cameraGetPos( cpos, 1 );
    for ( i = 0; i < 50; i++ )
    {
        if ( !rain[i].flag )
        {
            x = fieldrand( 3000 ) - 1500;
            y = fieldrand( 3000 ) - 1500;
            rain[i].pos[0] = x + cpos[0];
            rain[i].pos[1] = y + cpos[1];
            flag = 1;
        }
        ccTransPosW2P( tmp, rain[i].pos );
        ccTransPosP2W( wp, tmp );
        wp[2] = GetHeight( wp[0], wp[1] );
        sceVu0CopyVector( rain[i].eff->pos, wp );
        rain[i].eff->Draw( rain[i].anum );
        rain[i].anum++;
        if ( rain[i].anum == 20 )
        {
            rain[i].anum = 0;
            rain[i].anum2 = 0;
            rain[i].state = 1;
            rain[i].flag = 0;
            sceVu0CopyVector( rain[i].pos2, rain[i].pos );
            rain[i].pos2[2] += 10.0f;
        }
        if ( rain[i].state == 1 )
        {
            wp[2] = 10.0f + GetHeight( wp[0], wp[1] );
            sceVu0CopyVector( rain[i].mark->pos, wp );
            rain[i].mark->Draw( rain[i].anum2 );
            rain[i].anum2++;
            if ( rain[i].anum2 == 15 )
            {
                rain[i].state = 0;
            }
        }
    }
    if ( worldman->GetWeather() == 3 )
    {
        tcnt--;
        tcnt2--;
        if ( !tcnt )
        {
            thunder.type = fieldrand( 4000 ) / 1000;
            thunder.eff[thunder.type]->pos[0] = 0.0f;
            thunder.eff[thunder.type]->pos[1] = -12000.0f;
            thunder.eff[thunder.type]->pos[1] += fieldrand( 6000 ) - 3000;
            thunder.eff[thunder.type]->pos[2] = 900.0f;
            sceVu0UnitMatrix( m );
            if ( checkCameraType() == 1 )
            {
                cameraGetRot2( crot, 1 );
            }
            else
            {
                cameraGetRot( crot, 1 );
            }
            crot[0] = 0.0f;
            crot[1] = 0.0f;
            r = fieldrand( 157 ) / 100.0f - 0.785f;
            if ( crot[2] + r < -3.14f || crot[2] + r > 3.14f )
            {
                crot[2] = -1.0f * crot[2];
            }
            crot[2] += r;
            sceVu0RotMatrix( m, m, crot );
            sceVu0ApplyMatrix( thunder.eff[thunder.type]->pos, m, thunder.eff[thunder.type]->pos );
            thunder.cnt = 4;
            tcnt = fieldrand( 30 ) + 30;
        }
        if ( !tcnt2 )
        {
            scFadeDef->EntryFlash( 10, 0x80ffffff, 0.0f, 0.0f, SCREEN_WIDTH, SCREEN_HEIGHT );
            tcnt2 = fieldrand( 600 ) + 900;
            secnt = fieldrand( 20 ) + 30;
            seflag = 1;
        }
        if ( seflag )
        {
            secnt--;
        }
        if ( !secnt && seflag == 1 )
        {
            ccSeOn( 236 );
            seflag = 0;
        }
        if ( thunder.cnt )
        {
            thunder.eff[thunder.type]->pos[0] += ofs_x;
            thunder.eff[thunder.type]->pos[1] += ofs_y;
            thunder.eff[thunder.type]->Draw( 0 );
            thunder.eff[thunder.type]->pos[0] -= ofs_x;
            thunder.eff[thunder.type]->pos[1] -= ofs_y;
            thunder.cnt--;
        }
    }
}
#endif

/*
================
WORLD::DrawSnow
================
*/
void WORLD::DrawSnow()
{
    int i;
    int weather = worldman->GetWeather();

    if ( weather == 4 || weather == 5 )
    {
        if ( weather == 5 )
        {
            for ( i = 0; i < 200; i++ )
            {
                snow[i]->Move();
            }
            for ( i = 0; i < 200; i++ )
            {
                snow[i]->Draw();
            }
        }
        else
        {
            for ( i = 0; i < 100; i++ )
            {
                snow[i]->Move();
            }
            for ( i = 0; i < 100; i++ )
            {
                snow[i]->Draw();
            }
        }
    }
}

/*
================
WORLD::DrawEffect
================
*/
void WORLD::DrawEffect()
{
    int weather = worldman->GetWeather();
    static int sleep = 0;                    // recorded; nothing reads it
    int i;
    float dist;
    float tmp[4];
    float camPos[4];
    float expPos[4];
    float expSpd[4];
    float lmat[4][4];

    cameraGetPos( camPos, camID );
    if ( weather == 2 || weather == 3 )
    {
        DrawRain();
    }
    if ( fieldType == 7 )
    {
        for ( i = 0; i < fireNum; i++ )
        {
            ccTransPosW2P( tmp, firePos[i] );
            ccTransPosP2W( firePos[i], tmp );
            dist = ccGetDist( camPos, firePos[i] );
            if ( dist < 6500.0f && !( ccSys->count & 1 ) )
            {
                sceVu0UnitMatrix( lmat );
                sceVu0RotMatrixX( lmat, lmat, DEG2RAD( (unsigned short)ccRand() ) );
                sceVu0RotMatrixY( lmat, lmat, DEG2RAD( (unsigned short)ccRand() ) );
                sceVu0RotMatrixZ( lmat, lmat, DEG2RAD( (unsigned short)ccRand() ) );
                ccVu0ClearVector( expSpd );
                expSpd[0] = 10.0f;
                sceVu0ApplyMatrix( expSpd, lmat, expSpd );
                sceVu0CopyVector( expPos, firePos[i] );
                expPos[0] += expSpd[0];
                expPos[1] += expSpd[1];
                expPos[2] += expSpd[2];
                ccVu0ClearVector( expSpd );
                expSpd[0] = 1.0f;
                sceVu0ApplyMatrix( expSpd, lmat, expSpd );
                expSpd[2] += 2.5f;
                effSmoke( expPos, expSpd, 1.0f, 8, 208, 512, 32 );
            }
        }
    }
    DrawSnow();
    if ( !fieldType )
    {
        for ( i = 0; i < 16; i++ )
        {
            snow[i]->Move();
        }
        for ( i = 0; i < 16; i++ )
        {
            snow[i]->Draw();
        }
    }
    if ( fieldType == 2 || fieldType == 3 || fieldType == 5 || fieldType == 6 )
    {
        if ( smokeSleepTime )
        {
            smokeSleepTime--;
            if ( !smokeSleepTime )
            {
                smokeActiveTime = fieldrand( 300 );
                smokeActiveTime += 150;
                smokeAlpha = 1;
                smokeNum = fieldrand( 4 );
                smokeNum += 1;
            }
        }
        else
        {
            if ( smokeActiveTime )
            {
                smokeActiveTime--;
            }
            else
            {
                if ( smokeAlpha )
                {
                    smokeAlpha = smokeAlpha - 0.005f;
                }
                if ( smokeAlpha <= 0.0f )
                {
                    smokeSleepTime = fieldrand( 300 );
                    smokeSleepTime += 150;
                }
            }
            eff2d->transp = smokeAlpha;
            for ( i = 0; i < smokeNum; i++ )
            {
                SetSpriteDrawSize( eff2d, 512.0f, 512.0f );
                SetSpriteSrcSize( eff2d, 128, 128 );
                SetSpritePosInt( eff2d, smoke2d[i].x, smoke2d[i].y );
                SetSpriteCenter( eff2d, 0.0f, 0.0f );
                SetSpriteAlpha( eff2d, 96 );
                eff2d->MakePacket( 0, 1 );
                smoke2d[i].x += smoke2d[i].speedX;
                smoke2d[i].y += smoke2d[i].speedY;
                if ( !( smoke2d[i].x <= 512.0f && smoke2d[i].y <= 384.0f && smoke2d[i].y >= -512 ) )
                {
                    smoke2d[i].x = fieldrand( 512 );
                    smoke2d[i].x = -smoke2d[i].x;
                    smoke2d[i].y = fieldrand( 384 );
                    smoke2d[i].speedX = fieldrand( 20 );
                    smoke2d[i].speedX += 20;
                    smoke2d[i].speedY = fieldrand( 20 );
                    smoke2d[i].speedY -= 10;
                }
            }
            eff2d->SendPacketS();
        }
    }
    if ( worldman->GetTime() == 2 || isHacked == 3 || worldman->GetFieldType() == 9 )
    {
        if ( worldman->GetFieldType() == 9 )
        {
            if ( worldman->GetWeather() == 2 || worldman->GetWeather() == 3 )
            {
                return;
            }
            for ( i = 0; i < 15; i++ )
            {
                firefly2[i]->Move();
                firefly2[i]->Draw();
            }
        }
        else
        {
            for ( i = 0; i < 5; i++ )
            {
                firefly[i]->Move();
                firefly[i]->Draw();
            }
        }
    }
}

/*
================
WORLD::Draw
================
*/
void WORLD::Draw()
{
    static float u = 0.0f;
    static float v = 0.0f;
    int i;
    float m[4][4];
    float pos[4] = { 24000.0f, 24000.0f, 100.0f, 1.0f };
    float rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    float tmp[4];
    float ppos[4];
    float scale[4];
    ccMaterial *mat;
    ccObj *obj;

    if ( !snowfirst )
    {
        snowfirst = 1;
        if ( worldman->GetWeather() == 4 || worldman->GetWeather() == 5 )
        {
            for ( i = 0; i < 10; i++ )
            {
                DrawSnow();
            }
        }
    }
    if ( !game->inBattle )
    {
        DrawMiniMap();
    }
    worldman->dof2->MakePacket( &sysLayer );
    worldman->dof->MakePacket( &sysLayer );
    worldman->SetActiveLayer( 6 );
    if ( mirageWall )
    {
        sceVu0CopyVector( ppos, plw.pw->pos );
        ppos[2] = 0.0f;
        pos[0] = 0.0f;
        pos[1] = -6000.0f;
        if ( worldman->GetFieldType() == 0 || worldman->GetFieldType() == 1 )
        {
            pos[1] = -3000.0f;
        }
        pos[2] = 0.0f;
        pos[3] = 1.0f;
        if ( checkCameraType() == 1 )
        {
            cameraGetRot2( rot, 1 );
        }
        else
        {
            cameraGetRot( rot, checkCameraID() );
        }
        rot[0] = 0.0f;
        rot[1] = 0.0f;
        scale[0] = 1.3f;
        scale[1] = 1.0f;
        scale[2] = 1.0f;
        sceVu0UnitMatrix( m );
        sceVu0RotMatrix( m, m, rot );
        sceVu0ApplyMatrix( pos, m, pos );
        sceVu0AddVector( pos, ppos, pos );
        pos[3] = 1.0f;
        ccTransPosW2P( tmp, pos );
        ccTransPosP2W( pos, tmp );
        mirageWall->SetMatrix_PosRotXYZScale( pos, rot, scale );
        mirageWall->Animate();
        mirageWall->SetLocalTp( 0.7f );
        waterUVModifi( (ccObj *)mirageWall->GetSubstAdrsF( "OBJ_sfzair00", 0 ) );
        mirageWall->Draw();
    }
    if ( waterSurface2 )
    {
        mat = (ccMaterial *)effccs->GetSubstAdrsF( "MAT_sfzwat1_1", 0 );
        mat->u = ccFtoI12( u ) - mat->chunk->cropU;
        obj = (ccObj *)waterSurface3->GetSubstAdrsF( "OBJ_water00", 0 );
        SetObjUV( obj, 0.0f, v, 1 );
        worldman->SetActiveLayer( 1 );
        waterSurface2->GetWorldPos( pos );
        ccTransPosW2P( tmp, pos );
        ccTransPosP2W( pos, tmp );
        waterSurface->SetTransMatrix( pos );
        waterSurface->Animate();
        waterSurface->Draw();
        waterSurface3->SetTransMatrix( pos );
        waterSurface3->Animate();
        waterSurface3->Draw();
        worldman->SetActiveLayer( 6 );
        waterSurface2->SetTransMatrix( pos );
        waterSurface2->Animate();
        waterUVModifi( (ccObj *)waterSurface2->GetSubstAdrsF( "OBJ_water00", 0 ) );
        waterSurface2->Draw();
        u += 0.005f;
        v += 0.005f;
        if ( v > 1.0f )
        {
            u = 0.0f;
            v = 0.0f;
        }
    }
    worldman->refLayer->MakePacketDrawBuffTrans( texChunk );
    worldman->SetActiveLayer( 1 );
    objTexGrp->LockBlt();
    DrawObject();
    objTexGrp->UnlockBlt();
    objTexGrp->MakePacketLoadData( ccLayer::active );
    worldman->SetActiveLayer( 2 );
    objTexGrp2->LockBlt();
    for ( i = 0; i < KeyObjNum; i++ )
    {
        if ( fobj2[i]->type == 0 || fobj2[i]->type == 1 )
        {
            fobj2[i]->Draw();
        }
    }
    objTexGrp2->UnlockBlt();
    objTexGrp2->MakePacketLoadData( ccLayer::active );
    worldman->SetActiveLayer( 4 );
    floorTexGrp->LockBlt();
    DrawMesh();
    floorTexGrp->UnlockBlt();
    floorTexGrp->MakePacketLoadData( ccLayer::active );
    worldman->SetActiveLayer( 3 );
    DrawEffect();
    worldman->SetActiveLayer( 5 );
    if ( tobj )
    {
        tobj->Move();
        tobj->Draw();
    }
    if ( bird )
    {
        bird->Move();
        bird->Draw();
    }
    worldman->SetActiveLayer( 3 );
    if ( worldman->CheckLensFlare() )
    {
        float dist[6] = { 0.2f, 0.3f, 0.5f, 0.55f, 0.75f, 0.8f };
        char *dmynameP[7] = {
            "DMY_sfp7lig_1point",
            "DMY_sfp7lig_2point",
            "DMY_sfp7lig_3point",
            "DMY_sfp7lig_4point",
            "DMY_sfp7lig_5point",
            "DMY_sfp7lig_6point",
            "DMY_sfp7lig_7point",
        };
        char *dmynameK[7] = {
            "DMY_sfklig_1point",
            "DMY_sfklig_2point",
            "DMY_sfklig_3point",
            "DMY_sfklig_4point",
            "DMY_sfklig_5point",
            "DMY_sfklig_6point",
            "DMY_sfklig_7point",
        };
        char *dmynameG[7] = {
            "DMY_sfglig_1point",
            "DMY_sfglig_2point",
            "DMY_sfglig_3point",
            "DMY_sfglig_4point",
            "DMY_sfglig_5point",
            "DMY_sfglig_6point",
            "DMY_sfglig_7point",
        };
        char *dmynameH[7] = {
            "DMY_sfhlig_1point",
            "DMY_sfhlig_2point",
            "DMY_sfhlig_3point",
            "DMY_sfhlig_4point",
            "DMY_sfhlig_5point",
            "DMY_sfhlig_6point",
            "DMY_sfhlig_7point",
        };
        char *dmynameA[4] = {
            "DMY_sfalig_1point",
            "DMY_sfalig_2point",
            "DMY_sfalig_3point",
            "DMY_sfalig_4point",
        };
        char *dmynameB[4] = {
            "DMY_sfblig_1point",
            "DMY_sfblig_2point",
            "DMY_sfblig_3point",
            "DMY_sfblig_4point",
        };
        char *dmynameC[4] = {
            "DMY_sfclig_1point",
            "DMY_sfclig_2point",
            "DMY_sfclig_3point",
            "DMY_sfclig_4point",
        };
        char *dmynameD[4] = {
            "DMY_sfdlig_1point",
            "DMY_sfdlig_2point",
            "DMY_sfdlig_3point",
            "DMY_sfdlig_4point",
        };
        char *dmynameI[7] = {
            "DMY_sfilig_1point",
            "DMY_sfilig_2point",
            "DMY_sfilig_3point",
            "DMY_sfilig_4point",
            "DMY_sfilig_5point",
            "DMY_sfilig_6point",
            "DMY_sfilig_7point",
        };
        char *dmynameM[7] = {
            "DMY_sfmlig_1point",
            "DMY_sfmlig_2point",
            "DMY_sfmlig_3point",
            "DMY_sfmlig_4point",
            "DMY_sfmlig_5point",
            "DMY_sfmlig_6point",
            "DMY_sfmlig_7point",
        };
        switch ( fieldType )
        {
        case 0:
            lensflare->Draw( bgccs, dmynameA[bgNum], 1 );
            break;
        case 1:
            lensflare->Draw( bgccs, dmynameB[bgNum], 1 );
            break;
        case 2:
            lensflare->Draw( bgccs, dmynameC[bgNum], 1 );
            break;
        case 3:
            lensflare->Draw( bgccs, dmynameD[bgNum], 1 );
            break;
        case 5:
            lensflare->Draw( bgccs, dmynameG[bgNum], 1 );
            break;
        case 6:
            lensflare->Draw( bgccs, dmynameH[bgNum], 1 );
            break;
        case 7:
            lensflare->Draw( bgccs, dmynameI[bgNum], 1 );
            break;
        case 8:
            lensflare->Draw( bgccs, dmynameK[bgNum], 1 );
            break;
        case 9:
            lensflare->Draw( bgccs, dmynameM[bgNum], 1 );
            break;
        case 10:
            lensflare->Draw( bgccs, dmynameP[bgNum], 1 );
            break;
        }
    }
    switch ( fieldType )
    {
    case 0:
        DrawSteam( 1 );
        break;
    }
    DrawBG();
    worldman->SetActiveLayer( 0 );
}

/*
================
WORLD::SetCenter
================
*/
#ifdef NON_MATCHING // 005aa2b0 SetCenter__5WORLDFff OPEN: 51 of 71 words, size/frame: retail forms the address of field->mx and ->my (lui/ori/addu) after fptosi; ours uses the at-register form. A FIELD accessor returning int& gives the right size but takes the address before the call
void WORLD::SetCenter( float x, float y )
{
    float addy;
    float addx;
    int i;
    int j;

    ofs_x = x;
    ofs_y = y;
    field->mx = (int)( x / 600.0f );
    field->my = (int)( y / 600.0f );
    for ( i = 0; i < 40; i++ )
    {
        for ( j = 0; j < 40; j++ )
        {
            chip[i][j]->RelocateMesh( i, j );
        }
    }
}
#endif

/*
================
WORLD::AddCenter
================
*/
void WORLD::AddCenter( float x, float y )
{
    float ls[4] = { 0.0f, 0.0f, 2000.0f, 0.0f };
    float le[4] = { 0.0f, 0.0f, -100.0f, 0.0f };
    int skip;                                // recorded; nothing reads it

    ofs_x += x;
    ofs_y += y;
    field->flagx = 0;
    field->flagy = 0;
    if ( ofs_x > field->maxx )
    {
        ofs_x += field->minx - field->maxx;
    }
    else if ( ofs_x < field->minx )
    {
        ofs_x += field->maxx - field->minx;
    }
    if ( ofs_y > field->maxy )
    {
        ofs_y += field->miny - field->maxy;
    }
    else if ( ofs_y < field->miny )
    {
        ofs_y += field->maxy - field->miny;
    }
}

/*
================
WORLD::GetHeight
================
*/
#ifdef NON_MATCHING // 005aa520 GetHeight__5WORLDFff OPEN: 2 of 284 words, register: field loaded into a0, retail a2; exact with the unit in config/helper-regs.tsv
float WORLD::GetHeight( float xpos, float ypos )
{
    float x;                                 // recorded; nothing reads it
    float y;                                 // recorded; nothing reads it
    float xofs;
    float yofs;
    int mx;
    int my;
    float r;
    float x1;
    float y1;
    float z1;
    float x2;
    float y2;
    float z2;
    float x3;
    float y3;
    float z3;

    mx = xpos / 600.0f;
    my = ypos / 600.0f;
    if ( field->check3[mx / 2][my / 2] == 1 )
    {
        return -500.0f;
    }
    xofs = fmod( xpos, 600.0 );
    yofs = fmod( ypos, 600.0 );
    float v[6][4] = {
        { 0.0f, 600.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f },
        { 600.0f, 600.0f, 0.0f, 1.0f },
        { 600.0f, 0.0f, 0.0f, 1.0f },
        { 600.0f, 600.0f, 0.0f, 1.0f },
        { 0.0f, 0.0f, 0.0f, 1.0f },
    };
    float ls[4];
    float le[4];
    float ln[4];
    float n[4];
    v[0][2] = field->GetHeight( mx, my + 1 );
    v[1][2] = field->GetHeight( mx, my );
    v[2][2] = field->GetHeight( mx + 1, my + 1 );
    v[3][2] = field->GetHeight( mx + 1, my );
    v[4][2] = field->GetHeight( mx + 1, my + 1 );
    v[5][2] = field->GetHeight( mx, my );
    ls[0] = xofs;
    ls[1] = yofs;
    ls[2] = 2500.0f;
    le[0] = xofs;
    le[1] = yofs;
    le[2] = -1200.0f;
    x1 = v[0][0];
    y1 = v[0][1];
    z1 = v[0][2];
    x2 = v[1][0];
    y2 = v[1][1];
    z2 = v[1][2];
    x3 = v[2][0];
    y3 = v[2][1];
    z3 = v[2][2];
    ln[0] = ( y2 - y1 ) * ( z3 - z2 ) - ( z2 - z1 ) * ( y3 - y2 );
    ln[1] = ( z2 - z1 ) * ( x3 - x2 ) - ( x2 - x1 ) * ( z3 - z2 );
    ln[2] = ( x2 - x1 ) * ( y3 - y2 ) - ( y2 - y1 ) * ( x3 - x2 );
    sceVu0Normalize( n, ln );
    r = collisionLP( ls, le, v[0], v[1], v[2], n );
    if ( r != -1.0f )
    {
        return le[2];
    }
    ls[0] = xofs;
    ls[1] = yofs;
    ls[2] = 2500.0f;
    le[0] = xofs;
    le[1] = yofs;
    le[2] = -1200.0f;
    x1 = v[3][0];
    y1 = v[3][1];
    z1 = v[3][2];
    x2 = v[4][0];
    y2 = v[4][1];
    z2 = v[4][2];
    x3 = v[5][0];
    y3 = v[5][1];
    z3 = v[5][2];
    ln[0] = ( y2 - y1 ) * ( z3 - z2 ) - ( z2 - z1 ) * ( y3 - y2 );
    ln[1] = ( z2 - z1 ) * ( x3 - x2 ) - ( x2 - x1 ) * ( z3 - z2 );
    ln[2] = ( x2 - x1 ) * ( y3 - y2 ) - ( y2 - y1 ) * ( x3 - x2 );
    sceVu0Normalize( n, ln );
    r = collisionLP( ls, le, v[3], v[4], v[5], n );
    if ( r != -1.0f )
    {
        return le[2];
    }
    return -1.0f;
}
#endif

/*
================
WORLD::SetFood
================
*/
#ifdef NON_MATCHING // 005aa990 SetFood__5WORLDFv OPEN: 18 of 319 words, register: retail keeps the random index k in v0, ours in v1, in both food loops
void WORLD::SetFood()
{
    int i;
    int j;
    int k;
    ccSubstSearchResult result( 64 );
    ccCoord *coord;
    float pos[4];
    ccEntryParam param;
    int foodNum;
    int foodIndex[3];

    if ( water )
    {
        ccEntryParamClear( &param );
        sceVu0CopyVector( param.pos, fobj2[water]->wp );
        param.pos[2] = 0.0f;
        param.type = 1;
        param.id = 20;
        param.area = 1;
        param.entRoot = -1;
        param.areaNum = game->field;
        param.land = 0;
        g_entCtrl->entryObject( &param );
    }
    for ( i = 0; i < KeyObjNum; i++ )
    {
        result.num = 0;
        if ( fobj2[i]->anm )
        {
            fobj2[i]->anm->GetSubstAdrs( "OBJ_xgfood0a*", &result );
        }
        else
        {
            fobj2[i]->clump->GetObjAdrsF( "OBJ_xgfood0a*", 0, &result );
        }
        if ( result.num < 4 && result.num )
        {
            foodNum = fieldrand( result.num ) + 1;
            foodIndex[0] = 0;
            foodIndex[1] = 0;
            foodIndex[2] = 0;
            while ( foodNum )
            {
                do
                {
                    k = ccRand() % result.num;
                } while ( foodIndex[k] );
                foodIndex[k] = 1;
                coord = (ccCoord *)result.tbl[k].adrs;
                coord->GetWorldPos( pos );
                sceVu0AddVector( pos, pos, fobj2[i]->wp );
                pos[3] = 1.0f;
                ccEntryParamClear( &param );
                sceVu0CopyVector( param.pos, pos );
                param.type = 1;
                param.id = worldman->GetFood();
                param.area = 1;
                param.entRoot = -1;
                param.areaNum = game->field;
                param.land = 0;
                g_entCtrl->entryObject( &param );
                foodNum--;
            }
        }
    }
    for ( j = 0; j < 40; j++ )
    {
        for ( i = 0; i < 40; i++ )
        {
            result.num = 0;
            if ( fobj[i][j] )
            {
                if ( fobj[i][j]->anm )
                {
                    fobj[i][j]->anm->GetSubstAdrs( "OBJ_xgfood0a*", &result );
                }
                else
                {
                    fobj[i][j]->clump->GetObjAdrsF( "OBJ_xgfood0a*", 0, &result );
                }
                if ( result.num < 4 && result.num )
                {
                    foodNum = fieldrand( result.num ) + 1;
                    foodIndex[0] = 0;
                    foodIndex[1] = 0;
                    foodIndex[2] = 0;
                    while ( foodNum )
                    {
                        do
                        {
                            k = ccRand() % result.num;
                        } while ( foodIndex[k] );
                        foodIndex[k] = 1;
                        coord = (ccCoord *)result.tbl[k].adrs;
                        coord->GetWorldPos( pos );
                        sceVu0AddVector( pos, pos, fobj[i][j]->wp );
                        pos[3] = 1.0f;
                        ccEntryParamClear( &param );
                        sceVu0CopyVector( param.pos, pos );
                        param.type = 1;
                        param.id = worldman->GetFood();
                        param.area = 1;
                        param.entRoot = -1;
                        param.areaNum = game->field;
                        param.land = 0;
                        g_entCtrl->entryObject( &param );
                        foodNum--;
                    }
                }
            }
        }
    }
}
#endif

/*
================
WORLD::SetSpecialObj
================
*/
void WORLD::SetSpecialObj()
{
    int i;
    int j;
    int k;
    int idx;                                 // recorded; nothing reads it
    ccSubstSearchResult result( 64 );
    ccCoord *coord;
    float pos[4];
    float in0[4];
    float in1[4];
    ccEntryParam param;

    worldman->GetDungeonMarkerPoint( in0, in1 );
    ccEntryParamClear( &param );
    sceVu0CopyVector( param.pos, in0 );
    param.type = 1;
    param.id = 21;
    param.area = 1;
    param.entRoot = -1;
    param.areaNum = game->field;
    param.land = 0;
    switch ( worldman->eventAreaNumber )
    {
    case 28:
    case 39:
    case 40:
    case 41:
    case 42:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 78:
    case 79:
    case 80:
    case 81:
    case 82:
    case 109:
    case 110:
    case 111:
    case 112:
    case 113:
        break;
    default:
        g_entCtrl->entryObject( &param );
        sceVu0CopyVector( param.pos, in1 );
        g_entCtrl->entryObject( &param );
        break;
    }
    for ( i = 0; i < KeyObjNum; i++ )
    {
        result.num = 0;
        if ( fobj2[i]->anm )
        {
            fobj2[i]->anm->GetSubstAdrs( "OBJ_xgsymb*", &result );
        }
        else
        {
            fobj2[i]->clump->GetObjAdrsF( "OBJ_xgsymb*", 0, &result );
        }
        if ( result.num && fieldrand( 100 ) > 40 )
        {
            k = fieldrand( result.num );
            coord = (ccCoord *)result.tbl[k].adrs;
            coord->GetWorldPos( pos );
            sceVu0AddVector( pos, pos, fobj2[i]->wp );
            pos[3] = 1.0f;
            ccEntryParamClear( &param );
            sceVu0CopyVector( param.pos, pos );
            param.type = 1;
            param.id = 18;
            param.area = 1;
            param.entRoot = -1;
            param.areaNum = game->field;
            param.land = 0;
            g_entCtrl->entryObject( &param );
        }
    }
    for ( j = 0; j < 40; j++ )
    {
        for ( i = 0; i < 40; i++ )
        {
            result.num = 0;
            if ( fobj[i][j] )
            {
                if ( fobj[i][j]->anm )
                {
                    fobj[i][j]->anm->GetSubstAdrs( "OBJ_xgsymb*", &result );
                }
                if ( result.num && fieldrand( 100 ) > 40 )
                {
                    k = fieldrand( result.num );
                    coord = (ccCoord *)result.tbl[k].adrs;
                    coord->GetWorldPos( pos );
                    sceVu0AddVector( pos, pos, fobj[i][j]->wp );
                    pos[3] = 1.0f;
                    ccEntryParamClear( &param );
                    sceVu0CopyVector( param.pos, pos );
                    param.type = 1;
                    param.id = 18;
                    param.area = 1;
                    param.entRoot = -1;
                    param.areaNum = game->field;
                    param.land = 0;
                    g_entCtrl->entryObject( &param );
                }
            }
        }
    }
    if ( worldman->GetFieldType() == 7 )
    {
        for ( j = 0; j < 40; j++ )
        {
            for ( i = 0; i < 40; i++ )
            {
                if ( fobj[i][j] )
                {
                    result.num = 0;
                    if ( fobj[i][j]->anm )
                    {
                        fobj[i][j]->anm->GetSubstAdrs( "OBJ_roc1fire", &result );
                    }
                    if ( result.num )
                    {
                        coord = (ccCoord *)result.tbl[0].adrs;
                        coord->GetWorldPos( pos );
                        sceVu0AddVector( firePos[fireNum], pos, fobj[i][j]->wp );
                        firePos[fireNum][3] = 1.0f;
                        fireNum++;
                    }
                    result.num = 0;
                    if ( fobj[i][j]->anm )
                    {
                        fobj[i][j]->anm->GetSubstAdrs( "OBJ_roc3fire", &result );
                    }
                    if ( result.num )
                    {
                        coord = (ccCoord *)result.tbl[0].adrs;
                        coord->GetWorldPos( pos );
                        sceVu0AddVector( firePos[fireNum], pos, fobj[i][j]->wp );
                        firePos[fireNum][3] = 1.0f;
                        fireNum++;
                    }
                }
            }
        }
    }
}

/*
================
WORLD::SetMagicCircle
================
*/
#ifdef NON_MATCHING // 005ab610 SetMagicCircle__5WORLDFv OPEN: 2 of 269 words, register: retail a2, ours a0; exact with the unit in config/helper-regs.tsv
void WORLD::SetMagicCircle()
{
    int i;
    int j;
    int l;
    int m;
    int w;
    int h;
    int cnt;
    ccEntryParam param;
    int cNum = 0;
    int circle[16];
    int circleNum = 12;
    float pos[16][4];
    float dist;
    int k;

    for ( i = 0; i < 16; i++ )
    {
        circle[i] = 0;
    }
    switch ( worldman->wordparam->circleOfs )
    {
    case 0:
        circleNum = 4;
        break;
    case 1:
        circleNum = 8;
        break;
    case 2:
        circleNum = 12;
        break;
    case 3:
        return;
    }
    for ( i = 0; i < circleNum; i++ )
    {
        do
        {
            m = fieldrand( 16 );
        } while ( circle[m] == 1 );
        circle[m] = 1;
    }
    if ( game->field )
    {
        for ( i = 0; i < 16; i++ )
        {
            circle[i] = 1;
        }
    }
    for ( j = 0; j < 40; j += 10 )
    {
        for ( i = 0; i < 40; i += 10 )
        {
            do
            {
                cnt = 0;
                w = fieldrand( 10 );
                h = fieldrand( 10 );
                l = h;
                if ( !field->check[k = i + w][j + l] )
                {
                    ccEntryParamClear( &param );
                    field->CalcWorldMeshPosition( param.pos, k, j + l );
                    param.pos[2] = GetHeight( param.pos[0], param.pos[1] );
                    dist = ccGetDist( worldman->fieldStartPos, param.pos );
                    for ( m = 0; m < cNum; m++ )
                    {
                        if ( ccGetDist( pos[m], param.pos ) < 6000.0f )
                        {
                            dist = 4000.0f;
                        }
                    }
                    if ( dist > 3500.0f )
                    {
                        sceVu0CopyVector( pos[cNum], param.pos );
                        if ( worldman->eventAreaNumber != 14 )
                        {
                            if ( circle[cNum] )
                            {
                                param.type = 1;
                                param.id = 15;
                                param.area = 1;
                                param.entRoot = -1;
                                param.areaNum = game->field;
                                param.x = (int)( param.pos[0] / 600.0f );
                                param.y = (int)( param.pos[1] / 600.0f );
                                g_entCtrl->entryObject( &param );
                            }
                            else
                            {
                                param.type = 0;
                                param.id = -1;
                                param.area = 1;
                                param.entRoot = -1;
                                param.areaNum = game->field;
                                g_entCtrl->entryObject( &param );
                            }
                        }
                        cNum++;
                        if ( cNum == 16 )
                        {
                            return;
                        }
                        break;
                    }
                }
                else
                {
                    cnt++;
                }
            } while ( cnt != 100 );
        }
    }
}
#endif

/*
================
WORLD::SetCover
================
*/
void WORLD::SetCover()
{
    int i;
    int j;
    int err;                                 // recorded; nothing reads it
    FCOVER *fc;
    float xpos;
    float ypos;
    int x;
    int y;
    int t;
    float z;

    for ( i = 0; i < 40; i++ )
    {
        for ( j = 0; j < 40; j++ )
        {
            if ( field->check2[i][j] != 1 && !field->check3[i][j] )
            {
                t = fieldrand( 4 );
                xpos = 1200.0f * i;
                ypos = 1200.0f * j;
                switch ( t )
                {
                case 0:
                    y = 0;
                    x = 0;
                    xpos -= 300.0f;
                    ypos -= 300.0f;
                    break;
                case 1:
                    x = 1;
                    y = 0;
                    xpos += 300.0f;
                    ypos -= 300.0f;
                    break;
                case 2:
                    x = 0;
                    y = 1;
                    xpos -= 300.0f;
                    ypos += 300.0f;
                    break;
                case 3:
                    x = 1;
                    y = 1;
                    xpos += 300.0f;
                    ypos += 300.0f;
                    break;
                }
                z = GetHeight( xpos, ypos );
                fc = new FCOVER;
                fc->SetPosition( i, j, t, field, ccs, SmallMeshName[fieldType].p[fieldrand( SmallMeshName[fieldType].num )], z );
                fcover[i][j] = fc;
                field->SetSmallMESH( 2 * i + 1 + x, 2 * j + 1 + y, fcover[i][j]->model );
            }
        }
    }
}

/*
================
WORLD::SetDungeonEnter
================
*/
void WORLD::SetDungeonEnter( int index, FOBJECT_TABLE *tbl )
{
    FOBJECT2 *fp;
    int i;
    int x;
    int y;
    float dpos[4];
    float dist;
    ccDummyPosRotChunk *dmy;

    for ( i = 0; i <= 0; i++ )
    {
        while ( 1 )
        {
            x = fieldrand( 40 - tbl->p->w );
            y = fieldrand( 40 - tbl->p->h );
            if ( field->CheckMount( x, y, x + tbl->p->w, y + tbl->p->h ) ||
                 field->CheckArea( x, y, x + tbl->p->w, y + tbl->p->h ) )
            {
                continue;
            }
            if ( game->field )
            {
                dpos[0] = 1200.0f * x + 1200.0f * tbl->p->w / 2.0f;
                dpos[1] = 1200.0f * y + 1200.0f * tbl->p->h / 2.0f;
                dpos[2] = 0.0f;
                dpos[3] = 0.0f;
                dist = ccGetDist( worldman->fieldStartPos, dpos );
                if ( worldman->eventAreaNumber != 14 )
                {
                    if ( dist < 8000.0f )
                    {
                        continue;
                    }
                }
                else if ( !( dist < 8000.0f ) )
                {
                    continue;
                }
            }
            break;
        }
        if ( tbl->p->flat & 2 )
        {
            field->Flat( x, y, tbl->p->w * 3, tbl->p->h * 3 );
            field->Hide( x, y, tbl->p->w, tbl->p->h );
        }
        fp = new FOBJECT2;
        fp->type = 0;
        fp->SetPosition2( x, y, tbl->p->w, tbl->p->h, field, ccs, tbl->p->clumpname, tbl->p->anmname );
        fp->wp[2] = 0.0f;
        dx[index] = fp->mx;
        dy[index] = fp->my;
        worldman->dungeonPos[i][0] = fp->wp[0];
        worldman->dungeonPos[i][1] = fp->wp[1];
        worldman->dungeonPos[i][2] = 0.0f;
        float in0[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        float in1[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        dmy = (ccDummyPosRotChunk *)ccs->GetChunk( "DMY_inpoint0" );
        sceVu0AddVector( in0, in0, dmy->pos );
        sceVu0AddVector( in0, in0, fp->wp );
        dmy = (ccDummyPosRotChunk *)ccs->GetChunk( "DMY_inpoint1" );
        sceVu0AddVector( in1, in1, dmy->pos );
        sceVu0AddVector( in1, in1, fp->wp );
        worldman->SetDungeonMarkerPoint( in0, in1 );
        fp->HitEnable();
        fobj2[KeyObjNum] = fp;
        KeyObjNum++;
    }
}

/*
================
WORLD::SetKeyObject
================
*/
void WORLD::SetKeyObject( FOBJECT_TABLE *tbl, int loop )
{
    int i;
    int x;
    int y;
    int cnt = 0;
    FOBJECT_INFO_TABLE *ptr;
    int idx;
    FOBJECT2 *fp;

    for ( i = 0; i < loop; i++ )
    {
        ptr = tbl->p;
        idx = fieldrand( tbl->num );
        ptr += idx;
        while ( 1 )
        {
            x = fieldrand( 40 - ptr->w );
            y = fieldrand( 40 - ptr->h );
            if ( ( ptr->flat & 2 ) || ( ptr->flat & 4 ) )
            {
                if ( !field->CheckMount( x, y, x + ptr->w, y + ptr->h ) &&
                     !field->CheckArea( x, y, x + ptr->w, y + ptr->h ) )
                {
                    break;
                }
            }
            else if ( ptr->flat & 8 )
            {
                if ( !field->CheckMount( x, y, x + ptr->w, y + ptr->h ) &&
                     !field->CheckAreaHeight( x, y, ptr->w, ptr->h ) &&
                     !field->CheckArea( x, y, x + ptr->w, y + ptr->h ) )
                {
                    break;
                }
            }
            else if ( !field->CheckArea( x, y, x + ptr->w, y + ptr->h ) )
            {
                break;
            }
            if ( ++cnt == 300 )
            {
                return;
            }
        }
        if ( ptr->flat & 2 )
        {
            field->Flat( x, y, ptr->w * 3, ptr->h * 3 );
            field->Hide( x, y, ptr->w, ptr->h );
        }
        fp = new FOBJECT2;
        fp->type = 1;
        fp->idx = idx;
        fp->SetPosition2( x, y, ptr->w, ptr->h, field, ccs, ptr->clumpname, ptr->anmname );
        fp->wp[2] = GetHeight( fp->wp[0], fp->wp[1] );
        if ( ptr->flat & 2 )
        {
            fp->wp[2] = 0.0f;
        }
        fobj2[KeyObjNum] = fp;
        KeyObjNum++;
    }
}

/*
================
WORLD::SetSubObject
================
*/
void WORLD::SetSubObject( FOBJECT_TABLE *tbl, int loop )
{
    int i;
    int x;
    int y;
    int cnt = 0;
    FOBJECT_INFO_TABLE *ptr;
    int idx;
    FOBJECT2 *fp;

    for ( i = 0; i < loop; i++ )
    {
        ptr = tbl->p;
        idx = fieldrand( tbl->num );
        ptr += idx;
        while ( 1 )
        {
            x = fieldrand( 40 - ptr->w );
            y = fieldrand( 40 - ptr->h );
            if ( ( ptr->flat & 2 ) || ( ptr->flat & 4 ) )
            {
                if ( !field->CheckMount( x, y, x + ptr->w, y + ptr->h ) &&
                     !field->CheckArea( x, y, x + ptr->w, y + ptr->h ) )
                {
                    break;
                }
            }
            else if ( ptr->flat & 8 )
            {
                if ( !field->CheckMount( x, y, x + ptr->w, y + ptr->h ) &&
                     !field->CheckAreaHeight( x, y, ptr->w, ptr->h ) &&
                     !field->CheckArea( x, y, x + ptr->w, y + ptr->h ) )
                {
                    break;
                }
            }
            else if ( !field->CheckArea( x, y, x + ptr->w, y + ptr->h ) )
            {
                break;
            }
            if ( ++cnt == 300 )
            {
                return;
            }
        }
        if ( ( ptr->flat & 2 ) || ( ptr->flat & 4 ) )
        {
            field->Hide( x, y, ptr->w, ptr->h );
            field->Flat( x, y, ptr->w * 3, ptr->h * 3 );
        }
        fp = new FOBJECT2;
        fp->type = 2;
        fp->idx = idx;
        fp->SetPosition2( x, y, ptr->w, ptr->h, field, ccs, ptr->clumpname, ptr->anmname );
        fp->wp[2] = GetHeight( fp->wp[0], fp->wp[1] );
        if ( ( ptr->flat & 2 ) || ( ptr->flat & 4 ) )
        {
            fp->wp[2] = 0.0f;
        }
        fobj2[KeyObjNum] = fp;
        KeyObjNum++;
    }
}

/*
================
WORLD::SetLake
================
*/
void WORLD::SetLake( FOBJECT_TABLE *tbl )
{
    int i;
    int j;
    int x;
    int y;
    int cnt;
    int idx;
    FOBJECT_INFO_TABLE *ptr;
    FOBJECT2 *fp;

    ptr = tbl->p;
    idx = fieldrand( tbl->num );
    ptr += idx;
    do
    {
        x = fieldrand( 37 );
        y = fieldrand( 37 );
    } while ( field->CheckMount( x, y, x + 3, y + 3 ) || field->CheckArea( x, y, x + 3, y + 3 ) );
    field->Hide( x + 1, y + 1, 1, 1 );
    field->Flat( x, y, 9, 9 );
    for ( j = y; j < y + 3; j++ )
    {
        for ( i = x; i < x + 3; i++ )
        {
            field->check[i][j] = 1;
        }
    }
    fp = new FOBJECT2;
    fp->type = 7;
    fp->idx = idx;
    fp->SetPosition2( x + 1, y + 1, ptr->w, ptr->h, field, ccs, ptr->clumpname, ptr->anmname );
    fp->wp[2] = GetHeight( fp->wp[0], fp->wp[1] );
    fp->wp[2] = 0.0f;
    fobj2[KeyObjNum] = fp;
    water = KeyObjNum;
    waterSurface = new ccAnm;
    waterSurface->SetAnm( (ccAnmChunk *)effccs->GetChunk( "ANM_sfwat1_1a" ), 0 );
    waterSurface->SetTransMatrix( fp->wp );
    waterSurface2 = new ccAnm;
    waterSurface2->SetAnm( (ccAnmChunk *)effccs->GetChunk( "ANM_sfwat1_1a" ), 0 );
    waterSurface2->SetTransMatrix( fp->wp );
    waterSurface3 = new ccAnm;
    waterSurface3->SetAnm( (ccAnmChunk *)effccs->GetChunk( "ANM_sfwat1_1a" ), 0 );
    waterSurface3->SetTransMatrix( fp->wp );
    waterSurface->SetFogSw( 0 );
    waterSurface2->SetFogSw( 0 );
    waterSurface3->SetFogSw( 0 );
    KeyObjNum++;
}

/*
================
WORLD::SetBaseObject
================
*/
void WORLD::SetBaseObject( FOBJECT_TABLE *tbl, int loop )
{
    int i;
    int x;
    int y;
    int cnt = 0;
    FOBJECT_INFO_TABLE *ptr;
    int idx;
    FOBJECT *fp;

    for ( i = 0; i < loop; i++ )
    {
        ptr = tbl->p;
        idx = fieldrand( tbl->num );
        ptr += idx;
        while ( 1 )
        {
            x = fieldrand( 40 - ptr->w );
            y = fieldrand( 40 - ptr->h );
            if ( ( ptr->flat & 2 ) || ( ptr->flat & 4 ) )
            {
                if ( !field->CheckMount( x, y, x + ptr->w, y + ptr->h ) &&
                     !field->CheckArea( x, y, x + ptr->w, y + ptr->h ) )
                {
                    break;
                }
            }
            else if ( ptr->flat & 8 )
            {
                if ( !field->CheckMount( x, y, x + ptr->w, y + ptr->h ) &&
                     !field->CheckAreaHeight( x, y, ptr->w, ptr->h ) &&
                     !field->CheckArea( x, y, x + ptr->w, y + ptr->h ) )
                {
                    break;
                }
            }
            else if ( !field->CheckArea( x, y, x + ptr->w, y + ptr->h ) )
            {
                break;
            }
            if ( ++cnt == 300 )
            {
                return;
            }
        }
        if ( ptr->flat & 2 )
        {
            field->Flat( x, y, ptr->w * 3, ptr->h * 3 );
            field->Hide( x, y, ptr->w, ptr->h );
        }
        fp = new FOBJECT;
        fp->type = 3;
        fp->idx = idx;
        fp->SetPosition2( x, y, ptr->w, ptr->h, field, ccs, ptr->clumpname, ptr->anmname );
        fp->wp[2] = GetHeight( fp->wp[0], fp->wp[1] );
        if ( ptr->flat & 2 )
        {
            fp->wp[2] = 0.0f;
        }
        fobj[x][y] = fp;
    }
}

/*
================
WORLD::SetTreeObject
================
*/
void WORLD::SetTreeObject( FOBJECT_TABLE *tbl, int loop )
{
    int i;
    int x;
    int y;
    int cnt = 0;
    FOBJECT_INFO_TABLE *ptr;
    int idx;
    FOBJECT *fp;

    for ( i = 0; i < loop; i++ )
    {
        ptr = tbl->p;
        idx = fieldrand( tbl->num );
        ptr += idx;
        while ( 1 )
        {
            x = fieldrand( 40 - ptr->w );
            y = fieldrand( 40 - ptr->h );
            if ( ( ptr->flat & 2 ) || ( ptr->flat & 4 ) )
            {
                if ( !field->CheckMount( x, y, x + ptr->w, y + ptr->h ) &&
                     !field->CheckArea( x, y, x + ptr->w, y + ptr->h ) )
                {
                    break;
                }
            }
            else if ( ptr->flat & 8 )
            {
                if ( !field->CheckMount( x, y, x + ptr->w, y + ptr->h ) &&
                     !field->CheckAreaHeight( x, y, ptr->w, ptr->h ) &&
                     !field->CheckArea( x, y, x + ptr->w, y + ptr->h ) )
                {
                    break;
                }
            }
            else if ( !field->CheckArea( x, y, x + ptr->w, y + ptr->h ) )
            {
                break;
            }
            if ( ++cnt == 300 )
            {
                return;
            }
        }
        if ( ptr->flat & 2 )
        {
            field->Flat( x, y, ptr->w * 3, ptr->h * 3 );
            field->Hide( x, y, ptr->w, ptr->h );
        }
        fp = new FOBJECT;
        fp->type = 4;
        fp->idx = idx;
        fp->SetPosition2( x, y, ptr->w, ptr->h, field, ccs, ptr->clumpname, ptr->anmname );
        fp->wp[2] = GetHeight( fp->wp[0], fp->wp[1] );
        if ( ptr->flat & 2 )
        {
            fp->wp[2] = 0.0f;
        }
        fobj[x][y] = fp;
    }
}

/*
================
WORLD::SetTreeObject_B
================
*/
void WORLD::SetTreeObject_B( FOBJECT_TABLE *tbl, int loop )
{
    int i;
    int j;
    int x;
    int y;
    int cnt = 0;
    int len;
    FOBJECT_INFO_TABLE *ptr;
    FOBJECT *fp;

    for ( i = 0; i < loop; i++ )
    {
        len = fieldrand( 3 ) + 3;
        while ( 1 )
        {
            x = fieldrand( 40 - len );
            y = fieldrand( 39 );
            if ( !field->CheckMount( x, y, x + len, y + 1 ) && !field->CheckArea( x, y, x + len, y + 1 ) )
            {
                break;
            }
            if ( ++cnt == 300 )
            {
                return;
            }
        }
        field->Flat( x, y, len * 3, 3 );
        field->Hide( x, y, len, 1 );
        fp = new FOBJECT;
        fp->type = 4;
        fp->idx = fieldrand( 2 );
        ptr = tbl->p;
        ptr += fp->idx;
        fp->SetPosition2( x, y, ptr->w, ptr->h, field, ccs, ptr->clumpname, ptr->anmname );
        fp->wp[2] = 0.0f;
        fobj[x][y] = fp;
        for ( j = 0; j < len - 2; j++ )
        {
            fp = new FOBJECT;
            fp->type = 4;
            fp->idx = fieldrand( 2 ) + 2;
            ptr = tbl->p;
            ptr += fp->idx;
            fp->SetPosition2( x + j + 1, y, ptr->w, ptr->h, field, ccs, ptr->clumpname, ptr->anmname );
            fp->wp[2] = 0.0f;
            fobj[x + j + 1][y] = fp;
        }
        fp = new FOBJECT;
        fp->type = 4;
        fp->idx = 4;
        ptr = tbl->p;
        ptr += fp->idx;
        fp->SetPosition2( x + len - 1, y, ptr->w, ptr->h, field, ccs, ptr->clumpname, ptr->anmname );
        fp->wp[2] = 0.0f;
        fobj[x + len - 1][y] = fp;
    }
}

/*
================
WORLD::SetHackFlag
================
*/
void WORLD::SetHackFlag( int f )
{
    isHacked = f;
}

/*
================
WORLD::DrawSteam
================
*/
void WORLD::DrawSteam( int flag )
{
    static int life = 0;
    static int sleep = 0;
    static int num;
    static float step = 0.5f;
    static float pos[4];
    int i;
    int size;
    int cnt;
    float pos2[4];
    int x;
    int y;

    if ( !flag )
    {
        sleep = 0;
        step = 0.5f;
        num = 0;
        return;
    }
    if ( !sleep )
    {
        if ( !num )
        {
            x = fieldrand( 2000 ) - 1000;
            y = fieldrand( 2000 ) - 1000;
            pos[0] = x;
            pos[1] = y;
            ccTransPosP2W( pos, pos );
            pos[2] = 20.0f + GetHeight( pos[0], pos[1] );
            pos[3] = 1.0f;
            ccSeOn3D( 43, pos );
        }
        sleep = fieldrand( 4 ) + 3;
        cnt = fieldrand( 5 ) + 2;
        for ( i = 0; i < cnt; i++ )
        {
            pos2[0] = fieldrand( 50 );
            pos2[0] /= 100.0f;
            pos2[1] = fieldrand( 50 );
            pos2[1] /= 100.0f;
            pos2[2] = fieldrand( 10 ) + 10;
            pos2[3] = 1.0f;
            size = fieldrand( 5 ) + 3;
            life = fieldrand( 3 ) + 1;
            life *= 10;
            effSmoke( pos, pos2, size, life, 109, 512, 32 );
        }
        num++;
        if ( num == 8 )
        {
            sleep = fieldrand( 6 ) + 4;
            sleep *= 30;
            num = 0;
        }
    }
    sleep--;
}

/*
================
WORLD::ShowMap
================
*/
void WORLD::ShowMap()
{
    mapFlag = 1;
}


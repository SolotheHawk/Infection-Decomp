// sysdebug.cpp -- debug menu items: plain, on/off, push button, selector, menu and submenu

#include "system/sysdebug.h"
#include "system/system.h"
#include "system/font.h"

// invented names: SetFontPos places the font at a menu item; SetFontColor sets the font's first vertex colour from a ccSpriteColorTable entry (retail expands it
// at every colour switch; it belongs to ccSprite)
static inline void SetFontPos( ccFont *f, int x, int y )
{
    f->dx = x;
    f->dy = y;
}

static inline void SetFontColor( ccFont *f, unsigned long col )
{
    f->color[0][0] = ( col & 0xff ) | ( col & 0xff00 ) << 24;
    f->color[0][1] = ( f->color[0][1] & 0xffffffff00000000 ) | ( col & 0xff0000 ) >> 16;
}

/*
================
ccPrtChunkName
================
*/
void ccPrtChunkName( ccChunkIndex * )
{
    // TODO
}

/*
================
ccSysMenuItem::MenuFunc
================
*/
#ifdef NON_MATCHING // 00100cd0 MenuFunc__13ccSysMenuItemFv MATCH-PENDING: open: byte-exact except the HI16 addend of ccSpriteColorTable (retail +56 on all three hoisted lui, we emit +16)
int ccSysMenuItem::MenuFunc()
{
    switch ( status )
    {
    case 0:
        SetFontColor( font, ccSpriteColorTable[7] );
        break;
    case 1:
        SetFontColor( font, ccSpriteColorTable[2] );
        break;
    case 2:
        SetFontColor( font, ccSpriteColorTable[2] );
        break;
    }
    SetFontPos( font, x, y );
    font->MakePacketStr( name, 0 );
    return 0;
}
#endif

/*
================
ccSysMenuItemOnOff::MenuFunc
================
*/
#ifdef NON_MATCHING // 00100e20 MenuFunc__18ccSysMenuItemOnOffFv MATCH-PENDING: open: byte-exact except the HI16 addend of ccSpriteColorTable (retail +56 on all three hoisted lui, we emit +16)
int ccSysMenuItemOnOff::MenuFunc()
{
    char *str;

    switch ( status )
    {
    case 0:
        SetFontColor( font, ccSpriteColorTable[7] );
        break;
    case 1:
        SetFontColor( font, ccSpriteColorTable[2] );
        break;
    case 2:
        SetFontColor( font, ccSpriteColorTable[2] );
        break;
    }
    SetFontPos( font, x, y );
    font->MakePacketStr( name, 0 );
    if ( sw )
    {
        str = ":ON";
    }
    else
    {
        str = ":OFF";
    }
    font->MakePacketStr( str, 0 );
    if ( event & 0x2020 )
    {
        sw = ( sw + 1 ) & 1;
    }
    return 0;
}
#endif

/*
================
ccSysMenuItemPush::MenuFunc
================
*/
#ifdef NON_MATCHING // 00100fc0 MenuFunc__17ccSysMenuItemPushFv MATCH-PENDING: open: byte-exact except the HI16 addend of ccSpriteColorTable (retail +56 on all three hoisted lui, we emit +16)
int ccSysMenuItemPush::MenuFunc()
{
    switch ( status )
    {
    case 0:
        SetFontColor( font, ccSpriteColorTable[7] );
        break;
    case 1:
        SetFontColor( font, ccSpriteColorTable[2] );
        break;
    case 2:
        SetFontColor( font, ccSpriteColorTable[2] );
        break;
    }
    SetFontPos( font, x, y );
    font->MakePacketStr( name, 0 );
    if ( event & 0x20 )
    {
        if ( func )
        {
            func( this );
        }
        resetEvent = 0x800;
    }
    return 0;
}
#endif

/*
================
ccSysMenuItemSel::MenuFunc
================
*/
#ifdef NON_MATCHING // 00101140 MenuFunc__16ccSysMenuItemSelFv MATCH-PENDING: open: byte-exact except the HI16 addend of ccSpriteColorTable (retail +56 on all three hoisted lui, we emit +16)
int ccSysMenuItemSel::MenuFunc()
{
    switch ( status )
    {
    case 0:
        SetFontColor( font, ccSpriteColorTable[7] );
        break;
    case 1:
        SetFontColor( font, ccSpriteColorTable[2] );
        break;
    case 2:
        SetFontColor( font, ccSpriteColorTable[2] );
        break;
    }
    SetFontPos( font, x, y );
    font->MakePacketStr( name, 0 );
    if ( swmes )
    {
        font->MakePacketStr( swmes[sw], 0 );
        if ( event & 0x2020 )
        {
            sw = ( sw + 1 ) % swnum;
        }
        if ( ( event & 0x800 ) && func )
        {
            func( this );
        }
    }
    return 0;
}
#endif

/*
================
ccSysMenu::MenuFunc
================
*/
#ifdef NON_MATCHING // 00101310 MenuFunc__9ccSysMenuFv MATCH-PENDING: open: item->event = event keeps a dead zero-extension (dsll32/dsrl32) in retail that no spelling reproduced
int ccSysMenu::MenuFunc()
{
    ccSysMenuItem *item;
    int i;
    int ret;
    short ix;
    short iy;

    if ( event & 0x5000 )
    {
        event &= ~0x2020;
    }
    item = root;
    ret = 0;
    iy = y;
    ix = x;
    for ( i = 0; item; i++ )
    {
        item->x = ix;
        item->y = iy;
        if ( i == activeItem )
        {
            item->event = event; 0xffffffffUL;
            item->status = 1;
        }
        else
        {
            item->event = event; 0xffffffffUL;
            item->status = 0;
        }
        ret |= item->MenuFunc();
        item = item->next;
        iy += 12;
    }
    if ( ret == 0 && !( event & 0xa860 ) )
    {
        if ( event & 0x1000 )
        {
            activeItem--;
            if ( activeItem < 0 )
            {
                activeItem = itemMax - 1;
            }
        }
        if ( event & 0x4000 )
        {
            activeItem++;
            if ( activeItem > itemMax - 1 )
            {
                activeItem = 0;
            }
        }
    }
    return 0;
}
#endif

/*
================
ccSysSubMenu::MenuFunc
================
*/
#ifdef NON_MATCHING // 00101480 MenuFunc__12ccSysSubMenuFv MATCH-PENDING: open: byte-exact except the HI16 addend of ccSpriteColorTable (retail +56 on all three hoisted lui, we emit +16); open: item->event = event keeps a dead zero-extension (dsll32/dsrl32) in retail that no spelling reproduced
int ccSysSubMenu::MenuFunc()
{
    ccSysMenuItem *item;
    int i;
    int ret;
    short ix;
    short iy;

    switch ( status )
    {
    case 0:
        SetFontColor( font, ccSpriteColorTable[7] );
        break;
    case 1:
        SetFontColor( font, ccSpriteColorTable[2] );
        break;
    case 2:
        SetFontColor( font, ccSpriteColorTable[2] );
        break;
    }
    SetFontPos( font, x, y );
    font->MakePacketStr( name, 0 );
    SetFontPos( font, x + 72, y );
    font->MakePacketStr( ">", 0 );
    if ( flag == 0 )
    {
        if ( event & 0x2020 )
        {
            flag = 1;
            if ( event & 0x800 )
            {
                goto cancel;
            }
        }
        return 0;
    }
    item = root;
    ret = 0;
    iy = y;
    ix = x + 80;
    for ( i = 0; item; i++ )
    {
        item->x = ix;
        item->y = iy;
        if ( i == activeItem )
        {
            item->event = event; 0xffffffffUL;
            item->status = 1;
        }
        else
        {
            item->event = event; 0xffffffffUL;
            item->status = 0;
        }
        ret |= item->MenuFunc();
        item = item->next;
        iy += 12;
    }
    if ( ret == 0 )
    {
        if ( event & 0x800 )
        {
cancel:
            flag = 0;
            activeItem = 0;
            return 0;
        }
        else if ( event & 0x1000 )
        {
            activeItem--;
            if ( activeItem < 0 )
            {
                activeItem = itemMax - 1;
            }
        }
        else if ( event & 0x4000 )
        {
            activeItem++;
            if ( activeItem > itemMax - 1 )
            {
                activeItem = 0;
            }
        }
        else if ( event & 0x8000 )
        {
            flag = 0;
        }
    }
    return 1;
}
#endif


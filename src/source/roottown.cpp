// roottown.cpp -- ROOTTOWN: a root town's teardown, centre and height

#include "source/roottown.h"
#include "source/mother.h"
#include "source/sobj.h"
#include "source/world_man.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/sprite.h"
#include "system/sysdrawenv.h"
#include "system/syslayer.h"

/*
================
ROOTTOWN::~ROOTTOWN
================
*/
ROOTTOWN::~ROOTTOWN()
{
    int i;

    for ( i = 0; i < 50; i++ )
    {
        delete modelArray[i];
    }
    for ( i = 0; i < 15; i++ )
    {
        delete anmArray[i];
    }
    // stops before lightList[0]: the first light is never removed
    for ( i = lightNum - 1; i > 0; i-- )
    {
        ccDelLight( lightList[i] );
    }
    delete lgtAnm;
    delete bg;
    for ( i = 0; i < 3; i++ )
    {
        delete cbg[i];
    }
    delete worldman->mapLayer;
    delete map[0];
    delete map[1];
    delete map[2];
}

/*
================
ROOTTOWN::SetCenter
================
*/
void ROOTTOWN::SetCenter( float x, float y )
{
    cx = x;
    cy = y;
}

/*
================
ROOTTOWN::AddCenter
================
*/
void ROOTTOWN::AddCenter( float x, float y )
{
    cx += x;
    cy += y;
}

/*
================
ROOTTOWN::GetHeight
================
*/
float ROOTTOWN::GetHeight( float, float )
{
    return 0.0f;
}

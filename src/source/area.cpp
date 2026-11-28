// area.cpp -- EVENTAREA: an event area's construction, teardown and centre

#include "source/eventarea.h"
#include "source/sobj.h"
#include "system/libcc3d.h"
#include "system/libccs2.h"
#include "system/sysdrawenv.h"

/*
================
EVENTAREA::EVENTAREA
================
*/
EVENTAREA::EVENTAREA()
{
    int i;

    for ( i = 0; i < 6; i++ )
    {
        bg[i] = 0;
    }
}

/*
================
EVENTAREA::~EVENTAREA
================
*/
EVENTAREA::~EVENTAREA()
{
    int i;

    for ( i = 0; i < 50; i++ )
    {
        delete modelArray[i];
    }
    for ( i = 0; i < 25; i++ )
    {
        delete anmArray[i];
    }
    // stops before lightList[0]: the first light is never removed
    for ( i = lightNum - 1; i > 0; i-- )
    {
        ccDelLight( lightList[i] );
    }
    for ( i = 0; i < 6; i++ )
    {
        delete bg[i];
    }
    delete lgtAnm;
}

/*
================
EVENTAREA::SetCenter
================
*/
void EVENTAREA::SetCenter( float x, float y )
{
    cx = x;
    cy = y;
}

/*
================
EVENTAREA::AddCenter
================
*/
void EVENTAREA::AddCenter( float x, float y )
{
    cx += x;
    cy += y;
}

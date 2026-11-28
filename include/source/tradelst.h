// tradelst.h -- declarations shared by this module

#ifndef TRADELST_H
#define TRADELST_H

#include "system/font.h"

#include "source/sdmng.h"

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern short spcTradeRateTbl[17][14];
extern short npcTradeRateTbl[48][14];
extern ccTradeList spcDefTradeList[][16];
extern ccTradeList npcDefTradeList[][16];
extern ccItemList tpcTradeList[][3][4];

#endif // TRADELST_H

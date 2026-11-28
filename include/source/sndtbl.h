// sndtbl.h -- declarations shared by this module

#ifndef SNDTBL_H
#define SNDTBL_H

#include "source/sndlib.h"

#include "source/mother.h"

// globals this module defines, in address order (placed by tools/scripts/declare-globals)
extern SETBL seData[];
extern SQTBL sqVoltypeA[10][3];
extern SQTBL sqVoltypeC[10][3];
extern SQTBL sqVoltypeG[10][3];
extern SQTBL sqVoltypeI[10][3];
extern SQTBL sqVoltypeK[10][3];
extern SQTBL sqVoltypeM[10][3];
extern SQTBL sqVoltypeO[10][3];
extern SQTBL sqVoltypePiroshi[1][3];
extern SQTBL *sqVolTblField[];
extern SQTBL sqVolTblTown[4][3];
extern SQTBL sqVolTblDungeon[6][3];
extern SQTBL sqVolTblTitle[1][3];
extern SQTBL sqVolTblDesktop[1][3];
extern SQTBL sqVolTblToppage[1][3];
extern SQTBL sqVolTblEvent[46][3];
extern SQTBL sqVolTblStream[1][3];
extern CCSND_STR_BGM strBgm0090[3];
extern CCSND_STR_BGM strBgm0240[3];
extern CCSND_STR_BGM strBgm1310[2];
extern ccSndStrTbl strSndTbl[];

#endif // SNDTBL_H

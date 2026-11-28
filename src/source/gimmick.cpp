// gimmick.cpp -- ccGimmick: a gimmick object's construction and its affect hook

#include "source/gimmick.h"
#include "source/common.h"

/*
================
ccGimmick::ccGimmick
================
*/
ccGimmick::ccGimmick()
{
    gimId = actNum = actCnt = anmFlag = 0;
    skillID = skillStatus = 0;
    affectFunc = ccGimmickAffect;
}

/*
================
ccGimmickAffect
================
*/
void ccGimmickAffect( ccChar *p )
{
    ccGimmick *lgm;

    lgm = (ccGimmick *)p;
    lgm->affectFlag = 1;
}

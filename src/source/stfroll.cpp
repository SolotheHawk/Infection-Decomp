// stfroll.cpp -- TODO: one-line purpose

#include "source/stfroll.h"
#include "system/thread.h"

/*
================
ccTransCode2Name
================
*/
#ifdef NON_MATCHING // 00412410 ccTransCode2Name__FPUcPUci
static void ccTransCode2Name( unsigned char *outBuffer, unsigned char *inBuffer, int bufferSize )
{
    int readIndex;                           // t2
    // int readIndex;                           // t2 (listed again: an inner block's local of the same name)
    int i;                                   // a3
    char *playerRealName;                    // v0
    char *playerName;                        // v0
    int writeIndex;                          // v1
    // TODO
}
#endif

/*
================
ccThStaffRollDelete
================
*/
#ifdef NON_MATCHING // 00412570 ccThStaffRollDelete__FPv
void ccThStaffRollDelete( void *data )
{
    // TODO
}
#endif

/*
================
ccThStaffRoll
================
*/
#ifdef NON_MATCHING // 004125c0 ccThStaffRoll__FPv
void ccThStaffRoll( void *data )
{
    ccThStaffRollCtrl *sr;                   // v0
    ccTscb *tsm;                             // v0
    char * ccsNameTbl[4];                    // sp+48
    // TODO
}
#endif

/*
================
ccThStaffRollCtrl::ccThStaffRollCtrl
================
*/
#ifdef NON_MATCHING // 004126d0 __ct__17ccThStaffRollCtrlFv
ccThStaffRollCtrl::ccThStaffRollCtrl()
{
    ccSRDataGrp *grp;                        // a0
    int y;                                   // v0
    int x;                                   // v0
    ccThStaffRollLine *lineTbl;              // v0
    int i;                                   // v1
    // TODO
}
#endif

/*
================
ccThStaffRollCtrl::~ccThStaffRollCtrl
================
*/
#ifdef NON_MATCHING // 004129c0 __dt__17ccThStaffRollCtrlFv
ccThStaffRollCtrl::~ccThStaffRollCtrl()
{
    // TODO
}
#endif

/*
================
ccThStaffRollCtrl::Main
================
*/
#ifdef NON_MATCHING // 00412a80 Main__17ccThStaffRollCtrlFv
void ccThStaffRollCtrl::Main()
{
    // TODO
}
#endif

/*
================
ccThStaffRollCtrl::ChangeStatus
================
*/
#ifdef NON_MATCHING // 00412b50 ChangeStatus__17ccThStaffRollCtrlFi
void ccThStaffRollCtrl::ChangeStatus( int s )
{
    // TODO
}
#endif

/*
================
ccThStaffRollCtrl::ChangePage
================
*/
#ifdef NON_MATCHING // 00412b70 ChangePage__17ccThStaffRollCtrlFi
void ccThStaffRollCtrl::ChangePage( int n )
{
    char *bgName;                            // v0
    ccSRDataGrp *grp;                        // v0
    int pn;                                  // v0
    // TODO
}
#endif

/*
================
ccThStaffRollCtrl::BuildPage
================
*/
#ifdef NON_MATCHING // 00412d10 BuildPage__17ccThStaffRollCtrlFi
void ccThStaffRollCtrl::BuildPage( int page )
{
    int lineIndex;                           // v1
    int dataNum;                             // s2
    ccSRData *dataTbl;                       // s1
    ccSRDataGrp *grp;                        // a0
    int tblNum;                              // s1
    ccThStaffRollLine *lineTbl;              // s0
    // TODO
}
#endif

/*
================
ccThStaffRollCtrl::_Random
================
*/
#ifdef NON_MATCHING // 00412e50 _Random__17ccThStaffRollCtrlFv
void ccThStaffRollCtrl::_Random()
{
    int allStop;                             // s4
    int stopNum;                             // s3
    float ay;                                // sp+112
    float ax;                                // sp+112
    float cy;                                // sp+112
    float cx;                                // sp+112
    float h;                                 // sp+112
    float w;                                 // sp+112
    float t;                                 // $f20
    char *lineBuffer;                        // v0
    int i;                                   // s2
    ccThStaffRollLine *line;                 // s1
    // TODO
}
#endif

/*
================
ccThStaffRollCtrl::_Fix
================
*/
#ifdef NON_MATCHING // 00413210 _Fix__17ccThStaffRollCtrlFv
void ccThStaffRollCtrl::_Fix()
{
    ccMask *maskBG;                          // s0
    int i;                                   // s2
    float bgt;                               // $f21
    float t;                                 // $f20
    int allOut;                              // v0
    // int i;                                   // s2 (listed again: an inner block's local of the same name)
    ccThStaffRollLine *line;                 // s0
    // TODO
}
#endif

/*
================
ccThStaffRollCtrl::_End
================
*/
#ifdef NON_MATCHING // 00413410 _End__17ccThStaffRollCtrlFv
void ccThStaffRollCtrl::_End()
{
    ccMask *maskBG;                          // s0
    int i;                                   // s0
    float bgt;                               // $f21
    float t;                                 // $f20
    int tblNum;                              // s0
    ccThStaffRollLine *line;                 // s2
    // TODO
}
#endif

/*
================
ccThStaffRollCtrl::_BGOnly
================
*/
#ifdef NON_MATCHING // 00413690 _BGOnly__17ccThStaffRollCtrlFv
void ccThStaffRollCtrl::_BGOnly()
{
    ccMask *maskBG;                          // s0
    float t;                                 // $f20
    // TODO
}
#endif

/*
================
ccThStaffRollLine::ccThStaffRollLine
================
*/
#ifdef NON_MATCHING // 00413860 __ct__17ccThStaffRollLineFv
ccThStaffRollLine::ccThStaffRollLine()
{
    // TODO
}
#endif

/*
================
ccThStaffRollLine::~ccThStaffRollLine
================
*/
#ifdef NON_MATCHING // 00413910 __dt__17ccThStaffRollLineFv
ccThStaffRollLine::~ccThStaffRollLine()
{
    // TODO
}
#endif

/*
================
ccThStaffRollLine::Draw
================
*/
#ifdef NON_MATCHING // 00413990 Draw__17ccThStaffRollLineFPCc
void ccThStaffRollLine::Draw( char const *str )
{
    int i;                                   // a0
    char *viewBuffer;                        // v0
    char *stopStrBuffer;                     // v0
    char *stopFlgTbl;                        // v0
    ccKanji *kanji;                          // s0
    // TODO
}
#endif

/*
================
ccThStaffRollLine::Init
================
*/
#ifdef NON_MATCHING // 00413b10 Init__17ccThStaffRollLineFv
void ccThStaffRollLine::Init()
{
    // TODO
}
#endif

/*
================
ccThStaffRollLine::SetLink
================
*/
#ifdef NON_MATCHING // 00413bb0 SetLink__17ccThStaffRollLineFP8ccSRData
void ccThStaffRollLine::SetLink( ccSRData *data )
{
    LINKELEMENT_T *last;                     // v1
    LINKELEMENT_T *newElm;                   // v0
    // TODO
}
#endif

/*
================
ccThStaffRollLine::ClearLink
================
*/
#ifdef NON_MATCHING // 00413cc0 ClearLink__17ccThStaffRollLineFv
void ccThStaffRollLine::ClearLink()
{
    LINKELEMENT_T *next;                     // s1
    LINKELEMENT_T *elm;                      // s0
    // TODO
}
#endif

/*
================
ccThStaffRollLine::StopChar
================
*/
#ifdef NON_MATCHING // 00413d50 StopChar__17ccThStaffRollLineFi
void ccThStaffRollLine::StopChar( int n )
{
    int exitNum;                             // s0
    int index;                               // a1
    int tblNum;                              // v0
    char *tbl;                               // v0
    // TODO
}
#endif

/*
================
ccThStaffRollLine::Build
================
*/
#ifdef NON_MATCHING // 00413e50 Build__17ccThStaffRollLineFv
void ccThStaffRollLine::Build()
{
    char tmpBuffer[46];                      // sp+96
    int index;                               // s0
    int bytes;                               // v0
    int x;                                   // v0
    int len;                                 // v0
    ccSRData *data;                          // v0
    LINKELEMENT_T *link;                     // v0
    char *buffer;                            // v0
    // TODO
}
#endif

/*
================
ccThStaffRollLine::DrawFix
================
*/
#ifdef NON_MATCHING // 00414020 DrawFix__17ccThStaffRollLineFv
void ccThStaffRollLine::DrawFix()
{
    int y;                                   // v0
    int x;                                   // v0
    LINKELEMENT_T *link;                     // v0
    // TODO
}
#endif

/*
================
ccThStaffRollLine::Except
================
*/
#ifdef NON_MATCHING // 00414100 Except__17ccThStaffRollLineFv
void ccThStaffRollLine::Except()
{
    unsigned char *a;                        // v0
    char *orgnStrBuffer;                     // s1
    int i;                                   // a2
    int bytes;                               // a1
    int index;                               // s0
    ccSRData *data;                          // a0
    LINKELEMENT_T *link;                     // v0
    char *viewBuffer;                        // v0
    // TODO
}
#endif

/*
================
ccThStaffRollLine::DrawBackShadow
================
*/
#ifdef NON_MATCHING // 00414210 DrawBackShadow__17ccThStaffRollLineFP6ccMask
void ccThStaffRollLine::DrawBackShadow( ccMask * )
{
    float t;                                 // $f20
    int y;                                   // v1
    int x;                                   // v0
    ccKanji *kanji;                          // s0
    LINKELEMENT_T *link;                     // v0
    // TODO
}
#endif


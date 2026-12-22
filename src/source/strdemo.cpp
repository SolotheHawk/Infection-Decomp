// strdemo.cpp -- the effects the streamed cutscene demos run over their
// scenes, one thread function a demo, driven by the scenes' notes

#include "source/strdemo.h"
#include "source/calc.h"
#include "source/effect.h"
#include "source/sndlib.h"
#include "system/syshelper.h"
#include <string.h>

// invented names: the events of a scene's notes
enum
{
    NOTE_EVENT_MSG = 0x8001,
    NOTE_EVENT_EX = 0x8010,
    NOTE_EVENT_MSG_CLEAR = 0x8011,
};

static void Func_str7100( ccTscb *tscb );
static void Func_str8000( ccTscb *tscb );
static void Func_str8800( ccTscb *tscb );
static void Func_str0001( ccTscb *tscb );
static void Func_str0090( ccTscb *tscb );
static void Func_str0110( ccTscb *tscb );
static void Func_str0120( ccTscb *tscb );
static void Func_str0130( ccTscb *tscb );
static void Func_str0150( ccTscb *tscb );
static void Func_str0240( ccTscb *tscb );
static void Func_str0250( ccTscb *tscb );
static void Func_str0300( ccTscb *tscb );
static void Func_str0301( ccTscb *tscb );
static void Func_str0305( ccTscb *tscb );
static void Func_str0350( ccTscb *tscb );
static void Func_str0570( ccTscb *tscb );
static void Func_str0580( ccTscb *tscb );
static void Func_str0581( ccTscb *tscb );
static void Func_str0610( ccTscb *tscb );
static void Func_str9000( ccTscb *tscb );
static void Func_str9001( ccTscb *tscb );

static demoFuncTbl StreamDemoFuncTbl[23] = {
    { "str7100", Func_str7100 },
    { "str8000", Func_str8000 },
    { "str8800", Func_str8800 },
    { "str0001", Func_str0001 },
    { "str0090", Func_str0090 },
    { "str0110", Func_str0110 },
    { "str0120", Func_str0120 },
    { "str0130", Func_str0130 },
    { "str0150", Func_str0150 },
    { "str0240", Func_str0240 },
    { "str0250", Func_str0250 },
    { "str0300", Func_str0300 },
    { "str0301", Func_str0301 },
    { "str0305", Func_str0305 },
    { "str0350", Func_str0350 },
    { "str0570", Func_str0570 },
    { "str0580", Func_str0580 },
    { "str0581", Func_str0581 },
    { "str0610", Func_str0610 },
    { "str9101", Func_str9001 },
    { "str9104", Func_str9000 },
    { "str9102", Func_str8000 },
    { "", 0 },
};

// the scales of the three rocks of str0580
static float rockScaleTbl[4] = { 0.2f, 0.4f, 1.0f, 1.0f };

int eventMsg = -2;
static int vecWorkCnt;
static ccTscb *eventExTscb;
static ccTscb *eventExTscb2;
static unsigned int eventExNum;
static ccAnmNote eventExNoteTbl[8];
static unsigned int eventExNoteParamTbl[8];

// invented name: takes size bytes, rounded up to a quadword, off the
// scratchpad stack
static inline void *ccSpadAlloc( unsigned int size )
{
    void *p;

    size = ( size + 15 ) & ~15;
    p = (void *)ccSys->spadAdrs;
    ccSys->spadAdrs += size;
    return p;
}

// invented name: a random value from 0 up to max
static inline float ccRandMax( float max )
{
    return max * rand() / 2147483648.0f;
}

// invented name: takes the latest of the queued notes and its parameter
static inline ccAnmNote *ccGetEventExNote( unsigned int &param )
{
    if ( eventExNum )
    {
        eventExNum--;
        param = eventExNoteParamTbl[eventExNum];
        return &eventExNoteTbl[eventExNum];
    }
    param = 0;
    return 0;
}

/*
================
ccEventObj::SetObj
================
*/
#ifdef NON_MATCHING // 00184150 SetObj__10ccEventObjFUi
ccCoord *ccEventObj::SetObj( unsigned int eventNum )
{
    ccEventObjTbl *l_tbl;

    l_tbl = tbl;
    if ( l_tbl->eventNum < eventNum )
    {
        do
        {
            l_tbl++;
            if ( eventNum == l_tbl->eventNum )
            {
                goto found;
            }
        } while ( eventNum < l_tbl->eventNum );
    }
    else if ( eventNum < l_tbl->eventNum )
    {
        do
        {
            l_tbl--;
            if ( eventNum == l_tbl->eventNum )
            {
                goto found;
            }
        } while ( l_tbl->eventNum < eventNum );
    }
    return 0;

found:
    if ( l_tbl->name )
    {
        coord = (ccCoord *)ccs->GetSubstAdrsF( l_tbl->name, 1 );
    }
    tbl = l_tbl;
    return coord;
}
#endif

/*
================
ccStrPart::~ccStrPart
================
*/
#ifdef NON_MATCHING // 00184220 __dt__9ccStrPartFv
ccStrPart::~ccStrPart()
{
}
#endif

/*
================
ccPartCreate::~ccPartCreate
================
*/
#ifdef NON_MATCHING // 001842a0 __dt__12ccPartCreateFv
ccPartCreate::~ccPartCreate()
{
}
#endif

/*
================
ccStrPart::Ctrl
================
*/
#ifdef NON_MATCHING // 00184320 Ctrl__9ccStrPartFv
int ccStrPart::Ctrl()
{
    return 1;
}
#endif

/*
================
ccPartCreate::Ctrl
================
*/
#ifdef NON_MATCHING // 00184330 Ctrl__12ccPartCreateFv
int ccPartCreate::Ctrl()
{
    return 1;
}
#endif

/*
================
ccSetStreamDemoNote
================
*/
#ifdef NON_MATCHING // 00184340 ccSetStreamDemoNote__FP9ccAnmNote
static void ccSetStreamDemoNote( ccAnmNote *anmNote )
{
    switch ( anmNote->event )
    {
    case NOTE_EVENT_EX:
        if ( eventExTscb && eventExNum < 8 )
        {
            eventExNoteTbl[eventExNum] = *anmNote;
            eventExNoteParamTbl[eventExNum] = anmNote->param;
            eventExNum++;
        }
        break;
    case NOTE_EVENT_MSG_CLEAR:
        eventMsg = -1;
        break;
    case NOTE_EVENT_MSG:
        eventMsg = anmNote->param;
        break;
    }
    ccSndStreamSE( anmNote );
}
#endif

/*
================
ccGetStreamDemoMsg
================
*/
#ifdef NON_MATCHING // 00184440 ccGetStreamDemoMsg__Fv
int ccGetStreamDemoMsg()
{
    int value;

    value = eventMsg;
    eventMsg = -2;
    return value;
}
#endif

/*
================
Func_str8000
================
*/
#ifdef NON_MATCHING // 00184460 Func_str8000__FP6ccTscb
static void Func_str8000( ccTscb *tscb )
{
    unsigned int tim;
    unsigned int eventExNoteParam;
    ccAnmNote *eventExNote;
    ccBufferReverce_sc *br;
    ccBufferSampling_sc *bs;
    ccScFade_sc *fd;
    ccRasterNoizeSDM_sc *rn;
    ccStrEffectCtrl *ectrl;
    ccStream *ccs;

    ccs = (ccStream *)tscb->param[0];
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            default:
                switch ( eventExNoteParam % 10 )
                {
                case 1:
                    rn->Start();
                    break;
                case 2:
                    rn->Stop();
                    break;
                case 3:
                    br->flag = 1;
                    break;
                case 4:
                    br->flag = 0;
                    break;
                case 5:
                    bs->Reflex( 1.015f, 0x50808080 );
                    break;
                case 6:
                    bs->Stop();
                    break;
                case 7:
                    fd->Fade( 1, 0xffffff, 0x80ffffff );
                    break;
                case 8:
                    fd->Fade( 1, 0x80ffffff, 0xffffff );
                    break;
                }
                break;
            case 55:
                bs->Reflex( 1.125f, 0x48808080 );
                break;
            case 999:
                tim = ccs->frameEnd - ccs->frameNow;
                fd->Fade( tim, 0xffffff, 0x80ffffff );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
    while ( 1 )
    {
        tscb->Breath( 1 );
    }
}
#endif

/*
================
Func_str8800
================
*/
#ifdef NON_MATCHING // 00185170 Func_str8800__FP6ccTscb
static void Func_str8800( ccTscb *tscb )
{
    unsigned int tim;                        // s2
    unsigned int eventExNoteParam;           // a0
    ccAnmNote *eventExNote;                  // v0
    ccBufferReverce_sc *br;                  // fp
    ccBufferSampling_sc *bs;                 // s1
    ccScFade_sc *fd;                         // s0
    ccRasterNoizeSDM_sc *rn;                 // s5
    ccStrEffectCtrl *ectrl;                  // v0
    ccStream *ccs;                           // v0
    // TODO
}
#endif

/*
================
Func_str9001sub
================
*/
#ifdef NON_MATCHING // 00185e30 Func_str9001sub__FUiP15ccStrEffectCtrlP8ccStream
static void Func_str9001sub( unsigned int eventExNoteParam, ccStrEffectCtrl *ectrl, ccStream *ccs )
{
    unsigned int tim;                        // s1
    // TODO
}
#endif

/*
================
Func_str9001
================
*/
#ifdef NON_MATCHING // 00186210 Func_str9001__FP6ccTscb
static void Func_str9001( ccTscb *tscb )
{
    unsigned int eventExNoteParam;           // v0
    ccAnmNote *eventExNote;                  // v0
    ccBufferReverce_sc *br;                  // v0
    ccBufferSampling_sc *bs;                 // v0
    ccScFade_sc *fd;                         // v0
    ccRasterNoizeSDM_sc *rn;                 // v0
    ccStrEffectCtrl *ectrl;                  // v0
    ccStream *ccs;                           // v0
    // TODO
}
#endif

/*
================
Func_str9000
================
*/
#ifdef NON_MATCHING // 00186af0 Func_str9000__FP6ccTscb
static void Func_str9000( ccTscb *tscb )
{
    unsigned int tim;                        // s2
    unsigned int eventExNoteParam;           // a0
    ccAnmNote *eventExNote;                  // v0
    ccBufferReverce_sc *br;                  // fp
    ccBufferSampling_sc *bs;                 // s1
    ccScFade_sc *fd;                         // s0
    ccRasterNoizeSDM_sc *rn;                 // s5
    ccStrEffectCtrl *ectrl;                  // v0
    ccView *view;                            // sp+160
    ccStream *ccs;                           // v0
    // TODO
}
#endif

/*
================
Func_str7100
================
*/
#ifdef NON_MATCHING // 00187ad0 Func_str7100__FP6ccTscb
static void Func_str7100( ccTscb *tscb )
{
    unsigned int eventExNoteParam;           // a0
    ccAnmNote *eventExNote;                  // v0
    ccBufferReverce_sc *br;                  // s5
    ccBufferSampling_sc *bs;                 // s1
    ccScFade_sc *fd;                         // v0
    ccRasterNoizeSDM_sc *rn;                 // s0
    ccStrEffectCtrl *ectrl;                  // v0
    int ccsnum;                              // fp
    ccStream *ccs;                           // v0
    // TODO
}
#endif

/*
================
Func_str0001
================
*/
#ifdef NON_MATCHING // 001885d0 Func_str0001__FP6ccTscb
static void Func_str0001( ccTscb *tscb )
{
    unsigned int tim;                        // s2
    unsigned int eventExNoteParam;           // a0
    ccAnmNote *eventExNote;                  // v0
    ccBufferReverce_sc *br;                  // v0
    ccBufferSampling_sc *bs;                 // s1
    ccScFade_sc *fd;                         // s0
    ccRasterNoizeSDM_sc *rn;                 // s5
    ccStrEffectCtrl *ectrl;                  // v0
    ccObj *obj;                              // v0
    ccStream *ccs;                           // v0
    static float fogt[2];                           // 0x0034e370
    static char * fogOffObj[5];                     // 0x0030bd80
    // TODO
}
#endif

/*
================
Func_str0150
================
*/
#ifdef NON_MATCHING // 00189320 Func_str0150__FP6ccTscb
static void Func_str0150( ccTscb *tscb )
{
    unsigned int tim;                        // s2
    unsigned int eventExNoteParam;           // a0
    ccAnmNote *eventExNote;                  // v0
    ccScFade_sc *fd;                         // s0
    ccStrEffectCtrl *ectrl;                  // v0
    ccStream *ccs;                           // v0
    static char * fogObj0150[2];                    // 0x00377cf8
    // TODO
}
#endif

/*
================
Func_str0300
================
*/
#ifdef NON_MATCHING // 00189e10 Func_str0300__FP6ccTscb
static void Func_str0300( ccTscb *tscb )
{
    unsigned int tim;                        // s2
    unsigned int eventExNoteParam;           // a0
    ccAnmNote *eventExNote;                  // v0
    ccBufferReverce_sc *br;                  // fp
    ccBufferSampling_sc *bs;                 // s1
    ccScFade_sc *fd;                         // s0
    ccRasterNoizeSDM_sc *rn;                 // s5
    ccStrEffectCtrl *ectrl;                  // v0
    ccStream *ccs;                           // v0
    // TODO
}
#endif

/*
================
Func_str0240
================
*/
#ifdef NON_MATCHING // 0018abb0 Func_str0240__FP6ccTscb
static void Func_str0240( ccTscb *tscb )
{
    unsigned int tim;                        // s2
    unsigned int eventExNoteParam;           // a0
    ccAnmNote *eventExNote;                  // v0
    ccBufferReverce_sc *br;                  // v0
    ccBufferSampling_sc *bs;                 // v0
    ccScFade_sc *fd;                         // s1
    ccRasterNoizeSDM_sc *rn;                 // v0
    ccStrEffectCtrl *ectrl;                  // v0
    int hitRotCnt;                           // s0
    ccObj *kite;                             // v0
    ccStream *ccs;                           // v0
    // TODO
}
#endif

/*
================
Func_str0250
================
*/
#ifdef NON_MATCHING // 0018b700 Func_str0250__FP6ccTscb
static void Func_str0250( ccTscb *tscb )
{
    unsigned int tim;                        // s2
    unsigned int eventExNoteParam;           // a0
    ccAnmNote *eventExNote;                  // v0
    ccBufferReverce_sc *br;                  // fp
    ccBufferSampling_sc *bs;                 // s1
    ccScFade_sc *fd;                         // s0
    ccRasterNoizeSDM_sc *rn;                 // s5
    ccStrEffectCtrl *ectrl;                  // v0
    ccStream *ccs;                           // v0
    // TODO
}
#endif

/*
================
Func_str0570
================
*/
#ifdef NON_MATCHING // 0018c780 Func_str0570__FP6ccTscb
static void Func_str0570( ccTscb *tscb )
{
    unsigned int tim;                        // s2
    unsigned int eventExNoteParam;           // a0
    ccAnmNote *eventExNote;                  // v0
    ccBufferReverce_sc *br;                  // fp
    ccBufferSampling_sc *bs;                 // s1
    ccScFade_sc *fd;                         // s0
    ccRasterNoizeSDM_sc *rn;                 // s5
    ccStrEffectCtrl *ectrl;                  // v0
    ccStream *ccs;                           // v0
    // TODO
}
#endif

/*
================
ccObjPart0580::Ctrl
================
*/
#ifdef NON_MATCHING // 0018d7e0 Ctrl__13ccObjPart0580Fv
int ccObjPart0580::Ctrl()
{
    sceVu0AddVector( pos, pos, spd );
    sceVu0AddVector( spd, spd, acl );
    ccRotate( rot[1], rotspd[1] );
    ccRotate( rot[2], rotspd[2] );
    obj.SetMatrix_PosRotXYZScale( pos, rot, scale );
    if ( !obj.CheckBoundingBox() )
    {
        return 1;
    }
    obj.Draw( 1.0f );
    return 0;
}
#endif

/*
================
ccObjPartCreate0580::Ctrl
================
*/
#ifdef NON_MATCHING // 0018d8a0 Ctrl__19ccObjPartCreate0580Fv
int ccObjPartCreate0580::Ctrl()
{
    class S
    {
    public:
        sceVu0FMATRIX m0;
        sceVu0FVECTOR v0;
        sceVu0FVECTOR v1;
        sceVu0FVECTOR v2;
    };

    int rnum;
    ccObjPart0580 *op;
    S *s;
    int num;
    int i;

    if ( coord && param )
    {
        birthCnt1 = ( birthCnt1 & 0xfff ) + birthNum1;
        birthCnt2 = ( birthCnt2 & 0xfff ) + birthNum2;
        num = birthCnt2 >> 12;
        rnum = num ? rand() % num : 0;
        num = ( birthCnt1 >> 12 ) + rnum;
        for ( i = 0; i < num; i++ )
        {
            s = (S *)ccSpadAlloc( sizeof( S ) );
            op = new ccObjPart0580;
            grp->root.Add( op );
            coord->SetLWMatrix();
            ccVu0ZeroVector( s->v0 );
            ccVu0ZeroVector( s->v1 );
            ccVu0ZeroVector( s->v2 );
            sceVu0UnitMatrix( s->m0 );
            sceVu0RotMatrixZ( s->m0, s->m0, PI * ( ccRandMax( 360.0f ) - 180.0f ) / 180.0f );
            s->v0[0] = ccRandMax( param->offsetPosR );
            s->v1[0] = ccRandMax( param->xyspd );
            s->v2[0] = ccRandMax( param->xyacl );
            sceVu0ApplyMatrix( s->v0, s->m0, s->v0 );
            sceVu0ApplyMatrix( s->v1, s->m0, s->v1 );
            sceVu0ApplyMatrix( s->v2, s->m0, s->v2 );
            sceVu0AddVector( s->v0, s->v0, coord->lwMatrix[3] );
            s->v1[2] = param->zspd + ccRandMax( param->zspd2 );
            s->v2[2] = param->zacl;
            sceVu0CopyVector( op->pos, s->v0 );
            sceVu0CopyVector( op->spd, s->v1 );
            sceVu0CopyVector( op->acl, s->v2 );
            ccVu0ZeroVector( s->v0 );
            ccVu0ZeroVector( s->v1 );
            s->v0[0] = PI * ( -180.0f + ccRandMax( 360.0f ) ) / 180.0f;
            s->v0[1] = PI * ( -180.0f + ccRandMax( 360.0f ) ) / 180.0f;
            s->v1[1] = PI * ( param->yrot + ccRandMax( param->yrot2 ) ) / 180.0f;
            s->v1[2] = PI * ( param->zrot + ccRandMax( param->zrot2 ) ) / 180.0f;
            sceVu0CopyVector( op->rot, s->v0 );
            sceVu0CopyVector( op->rotspd, s->v1 );
            num = rand() % 3;
            s->v0[0] = s->v0[1] = s->v0[2] = rockScaleTbl[num];
            sceVu0CopyVector( op->scale, s->v0 );
            op->obj.Init( chunk[num], 0, 0 );
            ccSys->spadAdrs = (unsigned int)s;
        }
    }
    time++;
    if ( time < timeEnd )
    {
        return 0;
    }
    return 1;
}
#endif

/*
================
ccEffPart0580::Ctrl
================
*/
#ifdef NON_MATCHING // 0018dee0 Ctrl__13ccEffPart0580Fv
int ccEffPart0580::Ctrl()
{
    sceVu0AddVector( pos, pos, spd );
    sceVu0AddVector( spd, spd, acl );
    xscale += xscaleSpd;
    yscale += yscaleSpd;
    tr += trSpd;
    if ( tr < 0.01f )
    {
        return 1;
    }
    eff.transparency = tr;
    eff.scaleX = xscale;
    eff.scaleY = yscale;
    eff.Draw( pos, patNow );
    return 0;
}
#endif

/*
================
ccEffPart0580::Create
================
*/
#ifdef NON_MATCHING // 0018dfc0 Create__13ccEffPart0580FP12ccStrPartGrpP10ccEffChunkP7ccCoordP18ccEffPartParam0580
void ccEffPart0580::Create( ccStrPartGrp *grp, ccEffChunk *chunk, ccCoord *coord, ccEffPartParam0580 *param )
{
    class S
    {
    public:
        sceVu0FMATRIX m0;
        sceVu0FVECTOR v0;
    };

    ccEffPart0580 *pt;
    int i;
    int num;
    S *s;

    if ( coord && param )
    {
        s = (S *)ccSpadAlloc( sizeof( S ) );
        num = param->birthNum + ( param->birthNum2 ? rand() % param->birthNum2 : 0 );
        for ( i = 0; i < num; i++ )
        {
            pt = new ccEffPart0580;
            grp->root.Add( pt );
            coord->SetLWMatrix();
            ccVu0ZeroVector( s->v0 );
            sceVu0UnitMatrix( s->m0 );
            sceVu0RotMatrixZ( s->m0, s->m0, PI * ( ccRandMax( param->offsetPosA ) - 180.0f ) / 180.0f );
            s->v0[0] = ccRandMax( param->offsetPosR );
            sceVu0ApplyMatrix( s->v0, s->m0, s->v0 );
            sceVu0AddVector( s->v0, s->v0, coord->lwMatrix[3] );
            s->v0[2] += param->offsetPosZ + ccRandMax( param->offsetPosZ2 );
            pt->eff.Init( chunk, 1 );
            sceVu0CopyVector( pt->pos, s->v0 );
            sceVu0CopyVector( pt->spd, param->spd );
            sceVu0CopyVector( pt->acl, param->acl );
            pt->xscale = param->xscale;
            pt->yscale = param->yscale;
            pt->xscaleSpd = param->xscaleSpd;
            pt->yscaleSpd = param->yscaleSpd;
            pt->tr = param->tr;
            pt->trSpd = param->trSpd;
            pt->patNow = rand() % 4;
            pt->patNum = chunk->patNum;
            pt->eff.color = param->color;
        }
        ccSys->spadAdrs = (unsigned int)s;
    }
}
#endif

/*
================
Func_str0580
================
*/
#ifdef NON_MATCHING // 0018e340 Func_str0580__FP6ccTscb
static void Func_str0580( ccTscb *tscb )
{
    int i;                                   // s5
    unsigned int eventExNoteParam;           // v0
    ccAnmNote *eventExNote;                  // v0
    ccBufferShade_sc *sd;                    // v0
    ccBufferReverce_sc *br;                  // sp+176
    ccBufferSampling_sc *bs;                 // s1
    ccScFade_sc *fd;                         // s0
    ccRasterNoizeSDM_sc *rn;                 // fp
    ccStrEffectCtrl *ectrl;                  // v0
    ccStrPartGrp *part;                      // v0
    ccEventObj *evobj;                       // v0
    ccChunkSearchResult res;                 // sp+304
    // int i;                                   // a0 (listed again: an inner block's local of the same name)
    ccObjChunk * rockChunk[4];               // sp+272
    ccEffChunk *smeff;                       // sp+172
    ccStream *ccse;                          // v0
    ccStream *ccs;                           // v0
    // TODO
}
#endif

/*
================
Func_str0581
================
*/
#ifdef NON_MATCHING // 001904a0 Func_str0581__FP6ccTscb
static void Func_str0581( ccTscb *tscb )
{
    unsigned int eventExNoteParam;           // v0
    ccAnmNote *eventExNote;                  // v0
    ccBufferShade_sc *sd;                    // s5
    ccBufferReverce_sc *br;                  // sp+192
    ccBufferSampling_sc *bs;                 // s1
    ccScFade_sc *fd;                         // s0
    ccRasterNoizeSDM_sc *rn;                 // s6
    ccStrEffectCtrl *ectrl;                  // v0
    ccStrPartGrp *part;                      // v0
    ccEventObj *evobj;                       // v0
    ccEffChunk *smeff;                       // sp+188
    ccStream *ccse;                          // v0
    ccStream *ccs;                           // v0
    static char * fogOffObj[4];                     // 0x0030bf60
    // TODO
}
#endif

/*
================
Func_str0090
================
*/
#ifdef NON_MATCHING // 001919f0 Func_str0090__FP6ccTscb
static void Func_str0090( ccTscb *tscb )
{
    unsigned int eventExNoteParam;           // a0
    ccAnmNote *eventExNote;                  // v0
    ccBufferReverce_sc *br;                  // v0
    ccBufferSampling_sc *bs;                 // s0
    ccScFade_sc *fd;                         // v0
    ccRasterNoizeSDM_sc *rn;                 // v0
    ccStrEffectCtrl *ectrl;                  // v0
    ccStream *ccs;                           // v0
    // TODO
}
#endif

/*
================
Func_str0301
================
*/
#ifdef NON_MATCHING // 001923b0 Func_str0301__FP6ccTscb
static void Func_str0301( ccTscb *tscb )
{
    unsigned int tim;                        // s1
    unsigned int eventExNoteParam;           // a0
    ccAnmNote *eventExNote;                  // v0
    ccScFade_sc *fd;                         // s0
    ccStrEffectCtrl *ectrl;                  // v0
    ccStream *ccs;                           // v0
    // TODO
}
#endif

/*
================
Func_str0350
================
*/
#ifdef NON_MATCHING // 00192e80 Func_str0350__FP6ccTscb
static void Func_str0350( ccTscb *tscb )
{
    unsigned int tim;                        // s2
    unsigned int eventExNoteParam;           // a0
    ccAnmNote *eventExNote;                  // v0
    ccScFade_sc *fd;                         // s0
    ccStrEffectCtrl *ectrl;                  // v0
    ccStream *ccs;                           // v0
    static char * fogOffObj[2];                     // 0x00377d10
    // TODO
}
#endif

/*
================
Func_str0305
================
*/
#ifdef NON_MATCHING // 001938d0 Func_str0305__FP6ccTscb
static void Func_str0305( ccTscb *tscb )
{
    unsigned int tim;                        // s2
    unsigned int eventExNoteParam;           // a0
    ccAnmNote *eventExNote;                  // v0
    ccBufferReverce_sc *br;                  // v0
    ccBufferSampling_sc *bs;                 // s1
    ccScFade_sc *fd;                         // s0
    ccRasterNoizeSDM_sc *rn;                 // v0
    ccStrEffectCtrl *ectrl;                  // v0
    ccStream *ccs;                           // v0
    // TODO
}
#endif

/*
================
Func_str0110
================
*/
#ifdef NON_MATCHING // 00194410 Func_str0110__FP6ccTscb
static void Func_str0110( ccTscb *tscb )
{
    unsigned int eventExNoteParam;           // a0
    ccAnmNote *eventExNote;                  // v0
    ccBufferReverce_sc *br;                  // s5
    ccBufferSampling_sc *bs;                 // s1
    ccScFade_sc *fd;                         // v0
    ccRasterNoizeSDM_sc *rn;                 // s0
    ccStrEffectCtrl *ectrl;                  // v0
    ccStream *ccs;                           // v0
    // TODO
}
#endif

/*
================
Func_str0120
================
*/
#ifdef NON_MATCHING // 001950b0 Func_str0120__FP6ccTscb
static void Func_str0120( ccTscb *tscb )
{
    unsigned int eventExNoteParam;           // v0
    ccAnmNote *eventExNote;                  // v0
    int hitRotCntB;                          // s6
    int hitRotCntA;                          // s7
    ccBufferReverce_sc *br;                  // sp+160
    ccBufferSampling_sc *bs;                 // s1
    ccScFade_sc *fd;                         // s0
    ccRasterNoizeSDM_sc *rn;                 // s5
    ccStrEffectCtrl *ectrl;                  // v0
    ccStream *ccs;                           // v0
    // TODO
}
#endif

/*
================
Func_str0130
================
*/
#ifdef NON_MATCHING // 001961c0 Func_str0130__FP6ccTscb
static void Func_str0130( ccTscb *tscb )
{
    unsigned int tim;                        // s2
    unsigned int eventExNoteParam;           // a0
    ccAnmNote *eventExNote;                  // v0
    ccBufferReverce_sc *br;                  // v0
    ccBufferSampling_sc *bs;                 // fp
    ccScFade_sc *fd;                         // s0
    ccRasterNoizeSDM_sc *rn;                 // v0
    ccStrEffectCtrl *ectrl;                  // v0
    ccView *view;                            // sp+160
    ccStream *ccs;                           // v0
    // TODO
}
#endif

/*
================
Func_str0610
================
*/
#ifdef NON_MATCHING // 00196c00 Func_str0610__FP6ccTscb
static void Func_str0610( ccTscb *tscb )
{
    unsigned int tim;                        // s2
    unsigned int eventExNoteParam;           // a0
    ccAnmNote *eventExNote;                  // v0
    ccBufferSampling_sc *bs;                 // s1
    ccScFade_sc *fd;                         // s0
    ccStrEffectCtrl *ectrl;                  // v0
    ccStream *ccs;                           // v0
    static char * fogObj0610[2];                    // 0x00377d18
    // TODO
}
#endif

/*
================
ccInitStreamDemoThread
================
*/
#ifdef NON_MATCHING // 00197990 ccInitStreamDemoThread__Fv
void ccInitStreamDemoThread()
{
    eventExTscb = 0;
}
#endif

/*
================
ccEndStreamDemoThread
================
*/
#ifdef NON_MATCHING // 001979a0 ccEndStreamDemoThread__Fv
void ccEndStreamDemoThread()
{
    if ( eventExTscb )
    {
        eventExTscb->param[1] = 1;
        eventExTscb = 0;
    }
}
#endif

/*
================
ccSetStreamDemoThread
================
*/
#ifdef NON_MATCHING // 001979c0 ccSetStreamDemoThread__FP8ccStream
void ccSetStreamDemoThread( ccStream *ccs )
{
    demoFuncTbl *funcTbl;
    int sl;
    char ccsName[16];

    ccs->defaultLayer->view->divZ = 1000.0f;
    strEffectStopFlag = 0;
    if ( eventExTscb )
    {
        eventExTscb->param[1] = 1;
        eventExTscb = 0;
    }
    if ( eventExTscb2 )
    {
        eventExTscb2->param[1] = 2;
        eventExTscb2 = 0;
    }
    eventExNum = 0;
    eventMsg = -2;
    vecWorkCnt = 0;
    strcpy( ccsName, ccs->ccsName );
    sl = strlen( ccsName ) - 1;
    if ( ccsName[sl] == 'p' )
    {
        ccsName[sl] = '\0';
    }
    if ( ccsName[3] == '7' )
    {
        if ( ccsName[4] >= '0' && ccsName[4] < '5' )
        {
            ccsName[5] = '1';
            ccsName[5] = '0';
            ccsName[6] = '0';
        }
    }
    else if ( ccsName[3] == '8' )
    {
        if ( ccsName[4] == '8' )
        {
            ccsName[4] = '8';
            ccsName[5] = '0';
            ccsName[6] = '0';
        }
        else if ( ccsName[4] >= '1' && ccsName[4] < '4' )
        {
            ccsName[4] = '0';
            ccsName[5] = '0';
            ccsName[6] = '0';
        }
    }
    ccs->funcNoteProcess = ccSetStreamDemoNote;
    for ( funcTbl = StreamDemoFuncTbl; funcTbl->ccsName[0]; funcTbl++ )
    {
        if ( !strcmp( funcTbl->ccsName, ccsName ) )
        {
            if ( funcTbl->func )
            {
                eventExTscb = ccStartThread( (void (*)( void * ))funcTbl->func, 96, 2048 );
                eventExTscb->name = funcTbl->ccsName;
                eventExTscb->param[0] = (int)ccs;
                eventExTscb->param[1] = 0;
            }
            break;
        }
    }
}
#endif


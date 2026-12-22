// strdemo.cpp -- the effects the streamed cutscene demos run over their
// scenes, one thread function a demo, driven by the scenes' notes

#include "source/strdemo.h"
#include "source/calc.h"
#include "source/effect.h"
#include "source/sndlib.h"
#include "source/stream.h"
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
// the heights of the characters, for the effect of a transfer
static float charHeightTbl[18] = {
    160.0f, 190.0f, 190.0f, 190.0f, 185.0f, 220.0f, 180.0f, 180.0f, 210.0f,
    190.0f, 150.0f, 170.0f, 170.0f, 175.0f, 170.0f, 165.0f, 160.0f, 210.0f
};

// the positions the transfer effects are started at, used in turn
static float vecWork[8][4];

// the directions of the hit marks, in degrees
static float hitRot0240[7][4] = {
    { 0.0f, 30.0f, 180.0f, 0.0f }, { 0.0f, 30.0f, 0.0f, 0.0f },
    { 0.0f, 30.0f, 180.0f, 0.0f }, { 0.0f, 30.0f, 0.0f, 0.0f },
    { 0.0f, 30.0f, 180.0f, 0.0f }, { 0.0f, 30.0f, 0.0f, 0.0f },
    { 0.0f, 30.0f, 180.0f, 0.0f }
};
static float hitRot0120a[3][4] = {
    { 0.0f, 30.0f, 180.0f, 0.0f }, { 0.0f, 30.0f, 0.0f, 0.0f },
    { 0.0f, 30.0f, 180.0f, 0.0f }
};
static float hitRot0250[1][4] = { { 0.0f, 0.0f, 0.0f, 0.0f } };
static float hitRot0301[1][4] = { { 0.0f, 30.0f, 180.0f, 0.0f } };

// the names of the bosses' skills: the stream, its texture and the name's line
static BossSkillNameTbl bossSkillNameTbl[6] = {
    { "xeffect", "TEX_detadrain", 0 }, { "x01", "TEX_kbi_skl", 2 },
    { "x02", "TEX_kbi_skl", 2 },       { "x03", "TEX_kbi_skl", 2 },
    { "x04", "TEX_kbi_skl", 2 },       { "x51", "TEX_gol_skl", 1 }
};

// the parts str0580 and str0581 throw, and the notes and objects they are
// thrown at
static ccEffPartParam0580 p0580 = {
    { 0.0f, 0.0f, 12.0f, 0.0f }, { 0.0f, 0.0f, -0.01f, 0.0f },
    6.0f, 6.0f, 0.5f, 0.5f, 1.0f, -0.05f, 360.0f, 100.0f, 0.0f, 0.0f,
    1, 1, 0x80606060
};
static ccEffPartParam0580 p0580_1 = {
    { 10.0f, 0.0f, 4.0f, 0.0f }, { 0.0f, 0.0f, -0.05f, 0.0f },
    2.0f, 2.0f, 0.1f, 0.1f, 1.0f, -0.05f, 360.0f, 70.0f, 0.0f, 0.0f,
    3, 0, 0x80606060
};
static ccEffPartParam0580 p0580_2 = {
    { 0.0f, 0.0f, 25.0f, 0.0f }, { 0.0f, 0.0f, -0.01f, 0.0f },
    6.0f, 6.0f, 0.5f, 0.5f, 1.0f, -0.04f, 360.0f, 800.0f, 0.0f, -100.0f,
    5, 0, 0x80606060
};
static ccEffPartParam0580 p0580_4 = {
    { 7.0f, -7.0f, 0.5f, 0.0f }, { 0.0f, 0.0f, 0.0f, 0.0f },
    2.0f, 1.0f, 0.1f, 0.1f, 1.0f, -0.01f, 360.0f, 300.0f, 0.0f, -100.0f,
    20, 0, 0x40606060
};
static ccObjPartParam0580 p0580_3 = {
    15.0f, -0.0f, 80.0f, 20.0f, -6.0f, 800.0f, 1.0f, 10.0f, 2.0f, 20.0f,
    { 0x3000, 0x2000, 1 }
};
static ccPartParam0580 p0580_0 = { &p0580_2, &p0580_3 };
static ccEventObjTbl eventObjTbl_0580[104] = {
    { 0, "EXT_t0", 2, &p0580_0 },
    { 500, "OBJ_pas_center01", 2, &p0580_0 },
    { 501, "OBJ_pas_center02", 2, &p0580_0 },
    { 502, "OBJ_pas_center03", 2, &p0580_0 },
    { 503, "OBJ_pas_center05", 2, &p0580_0 },
    { 504, "OBJ_pas_center04", 2, &p0580_0 },
    { 505, "OBJ_pas_center26", 2, &p0580_0 },
    { 506, "OBJ_pas_center06", 2, &p0580_0 },
    { 507, "OBJ_pas_center07", 2, &p0580_0 },
    { 508, "OBJ_pas_center08", 2, &p0580_0 },
    { 509, "OBJ_pas_center09", 2, &p0580_0 },
    { 510, "OBJ_pas_center10", 2, &p0580_0 },
    { 511, "OBJ_pas_center11", 2, &p0580_0 },
    { 512, "OBJ_pas_center12", 2, &p0580_0 },
    { 513, "OBJ_pas_center13", 2, &p0580_0 },
    { 514, "OBJ_pas_center14", 2, &p0580_0 },
    { 515, "OBJ_pas_center15", 2, &p0580_0 },
    { 516, "OBJ_pas_center26", 2, &p0580_0 },
    { 517, "OBJ_pas_center06", 2, &p0580_0 },
    { 518, "OBJ_pas_center07", 2, &p0580_0 },
    { 519, "OBJ_pas_center08", 2, &p0580_0 },
    { 520, "OBJ_pas_center09", 2, &p0580_0 },
    { 521, "OBJ_pas_center10", 2, &p0580_0 },
    { 522, "OBJ_pas_center11", 2, &p0580_0 },
    { 523, "OBJ_pas_center12", 2, &p0580_0 },
    { 524, "OBJ_pas_center13", 2, &p0580_0 },
    { 525, "OBJ_pas_center14", 2, &p0580_0 },
    { 526, "OBJ_pas_center15", 2, &p0580_0 },
    { 527, "OBJ_pas_center16", 2, &p0580_0 },
    { 528, "OBJ_pas_center17", 2, &p0580_0 },
    { 529, "OBJ_pas_center18", 2, &p0580_0 },
    { 530, "OBJ_pas_center19", 2, &p0580_0 },
    { 531, "OBJ_pas_center20", 2, &p0580_0 },
    { 532, "OBJ_pas_center21", 2, &p0580_0 },
    { 533, "OBJ_pas_center27", 2, &p0580_0 },
    { 534, "OBJ_pas_center22", 2, &p0580_0 },
    { 535, "OBJ_pas_center23", 2, &p0580_0 },
    { 536, "OBJ_pas_center24", 2, &p0580_0 },
    { 537, "OBJ_pas_center25", 2, &p0580_0 },
    { 538, "OBJ_pas_center28", 2, &p0580_0 },
    { 539, "OBJ_pas_center30", 2, &p0580_0 },
    { 540, "OBJ_pas_center31", 2, &p0580_0 },
    { 541, "OBJ_pas_center32", 2, &p0580_0 },
    { 542, "OBJ_pas_center34", 2, &p0580_0 },
    { 543, "OBJ_pas_center35", 2, &p0580_0 },
    { 544, "OBJ_pas_center36", 2, &p0580_0 },
    { 545, "OBJ_pas_center37", 2, &p0580_0 },
    { 546, "OBJ_pas_center38", 2, &p0580_0 },
    { 547, "OBJ_pas_center39", 2, &p0580_0 },
    { 548, "OBJ_pas_center40", 2, &p0580_0 },
    { 549, "OBJ_pas_center41", 2, &p0580_0 },
    { 550, "OBJ_pas_center42", 2, &p0580_0 },
    { 551, "OBJ_pas_center43", 2, &p0580_0 },
    { 552, "OBJ_pas_center44", 2, &p0580_0 },
    { 553, "OBJ_pas_center45", 2, &p0580_0 },
    { 554, "OBJ_pas_center46", 2, &p0580_0 },
    { 555, "OBJ_pas_center47", 2, &p0580_0 },
    { 556, "OBJ_pas_center48", 2, &p0580_0 },
    { 557, "OBJ_pas_center49", 2, &p0580_0 },
    { 558, "OBJ_pas_center50", 2, &p0580_0 },
    { 559, "OBJ_pas_center51", 2, &p0580_0 },
    { 560, "EXT_ex0b_l06b", 2, &p0580_0 },
    { 561, "OBJ_pas_center53", 2, &p0580_0 },
    { 562, "EXT_ex0b_l04", 2, &p0580_0 },
    { 563, "OBJ_pas_center34", 2, &p0580_0 },
    { 564, "OBJ_pas_center35", 2, &p0580_0 },
    { 565, "OBJ_pas_center36", 2, &p0580_0 },
    { 566, "OBJ_pas_center37", 2, &p0580_0 },
    { 567, "OBJ_pas_center38", 2, &p0580_0 },
    { 568, "OBJ_pas_center39", 2, &p0580_0 },
    { 569, "OBJ_pas_center40", 2, &p0580_0 },
    { 570, "OBJ_pas_center41", 2, &p0580_0 },
    { 571, "OBJ_pas_center42", 2, &p0580_0 },
    { 572, "OBJ_pas_center43", 2, &p0580_0 },
    { 573, "OBJ_pas_center44", 2, &p0580_0 },
    { 574, "OBJ_pas_center45", 2, &p0580_0 },
    { 575, "OBJ_pas_center46", 2, &p0580_0 },
    { 576, "OBJ_pas_center47", 2, &p0580_0 },
    { 577, "OBJ_pas_center48", 2, &p0580_0 },
    { 578, "OBJ_pas_center49", 2, &p0580_0 },
    { 579, "OBJ_pas_center50", 2, &p0580_0 },
    { 580, "OBJ_pas_center51", 2, &p0580_0 },
    { 581, "EXT_ex0b_l06b", 2, &p0580_0 },
    { 582, "OBJ_pas_center01", 0, &p0580 },
    { 583, "EXT_ex0b_l03", 2, &p0580_0 },
    { 584, "EXT_ex0b_l04", 0, &p0580 },
    { 585, "EXT_ex0b_l02", 0, &p0580 },
    { 586, "EXT_ex0b_l01", 0, &p0580 },
    { 587, "OBJ_pas_center34", 2, &p0580_0 },
    { 588, "OBJ_pas_center35", 2, &p0580_0 },
    { 589, "OBJ_pas_center36", 2, &p0580_0 },
    { 590, "OBJ_pas_center37", 2, &p0580_0 },
    { 591, "OBJ_pas_center38", 2, &p0580_0 },
    { 592, "OBJ_pas_center39", 2, &p0580_0 },
    { 593, "OBJ_pas_center40", 2, &p0580_0 },
    { 594, "OBJ_pas_center41", 2, &p0580_0 },
    { 595, "OBJ_pas_center42", 2, &p0580_0 },
    { 596, "OBJ_pas_center43", 2, &p0580_0 },
    { 597, "OBJ_pas_center44", 2, &p0580_0 },
    { 598, "OBJ_pas_center45", 2, &p0580_0 },
    { 599, "OBJ_pas_center46", 2, &p0580_0 },
    { 600, "OBJ_pas_center47", 2, &p0580_0 },
    { 601, "OBJ_eda_center01", 2, &p0580_0 },
    { 100000, 0, 0, 0 }
};
static ccEventObjTbl eventObjTbl_0581[6] = {
    { 0, "EXT_t0", 2, &p0580_0 },
    { 602, "EXT_t0", 0, &p0580_1 },
    { 603, "EXT_t0", 0, &p0580_1 },
    { 604, "EXT_t0", 0, &p0580_1 },
    { 607, "OBJ_marker01", 0, &p0580_4 },
    { 100000, 0, 0, 0 }
};
static float str0581Fog[2] = { 30000.0f, 50000.0f };


static float rockScaleTbl[4] = { 0.2f, 0.4f, 1.0f, 1.0f };

int eventMsg = -2;
static int vecWorkCnt;
static ccTscb *eventExTscb;
static ccTscb *eventExTscb2;
static unsigned int eventExNum;
static ccAnmNote eventExNoteTbl[8];
static unsigned int eventExNoteParamTbl[8];

// invented name: a stream of the scene's, under its name or under its name
// with a p added
static inline ccStream *ccGetStreamCcs( char const *name )
{
    ccStream *ccs;
    char buf[16];
    int len;

    ccs = ccStream::GetCCSAdrsNE( name );
    if ( !ccs )
    {
        len = strlen( name );
        strcpy( buf, name );
        buf[len] = 'p';
        buf[len + 1] = 0;
        ccs = ccStream::GetCCSAdrs( buf );
    }
    return ccs;
}

// the name's sprite is made only on the screens that show the game
inline BossSkillName::BossSkillName( int no )
{
    BossSkillNameTbl *tbl = &bossSkillNameTbl[no];

    if ( !game || game->status == 2 || game->status == 7 )
    {
        layer = 0;
        mask = 0;
    }
    else
    {
        layer = new ccLayer( 101, 0 );
        mask = new ccMask( 128, 0 );
        mask->layer = layer;
        mask->SetTex( tbl->ccsName, tbl->texName, 1 );
        index = tbl->index;
    }
}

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

// invented name: the frames a stream still has to play. A pass-through
// helper: only the order its two arguments are loaded in shows it, so the
// functions that use it are MATCH-PENDING
static inline unsigned int ccFramesLeft( unsigned int end, unsigned int now )
{
    return end - now;
}

// invented name: switches an object's fog (retail inlines it, with the switch
// as its parameter; effect2.cpp has the same helper)
static inline void ccSetObjFogSw( ccObj *obj, int sw )
{
    obj->fogSW = sw;
}

// invented name: switches the fog of the stream's objects named in a list
// that ends with an empty name
static inline void ccSetStreamFogSw( ccStream *ccs, char **names, int sw )
{
    int i;
    ccObj *obj;

    for ( i = 0; names[i][0]; i++ )
    {
        obj = (ccObj *)ccs->GetSubstAdrsF( names[i], 0 );
        if ( obj )
        {
            ccSetObjFogSw( obj, sw );
        }
    }
}

// invented name: the stream a demo thread was started on. A pass-through
// helper: only the register the stream is kept in shows it
static inline ccStream *ccGetDemoStream( ccTscb *tscb )
{
    return (ccStream *)tscb->param[0];
}

// invented name: a random number under n, 0 if n is 0
static inline int ccRandInt( int n )
{
    return n ? rand() % n : 0;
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

// invented name: a transfer effect at the object a note names, as tall as
// that character
static inline void ccTransferStrNote( ccAnmNote *note, int chara, ccLayer *layer )
{
    if ( layer )
    {
        note->coord->SetLWMatrix();
        sceVu0CopyVector( vecWork[vecWorkCnt], note->coord->lwMatrix[3] );
        effTransferStr( vecWork[vecWorkCnt], charHeightTbl[chara], layer );
        vecWorkCnt++;
        if ( vecWorkCnt >= 8 )
        {
            vecWorkCnt = 0;
        }
    }
}

// invented name: a hit mark at the object a note names, turned by rot degrees
static inline void ccHitMarkStrNote( ccAnmNote *note, float *rot, ccLayer *layer )
{
    float r[4];

    if ( layer )
    {
        r[0] = rot[0] * PI / 180.0f;
        r[1] = rot[1] * PI / 180.0f;
        r[2] = rot[2] * PI / 180.0f;
        note->coord->SetLWMatrix();
        sceVu0CopyVector( vecWork[vecWorkCnt], note->coord->lwMatrix[3] );
        effHitMarkStr( vecWork[vecWorkCnt], r, layer );
        vecWorkCnt++;
        if ( vecWorkCnt >= 8 )
        {
            vecWorkCnt = 0;
        }
    }
}

/*
================
ccEventObj::SetObj
================
*/
#ifdef NON_MATCHING // 00184150 SetObj__10ccEventObjFUi OPEN: 12 of 50 words, register/schedule: retail loads the entry's number into v1, ours into v0 (the debug info has l_tbl in v0 while the code keeps it in s0; an inline search does not reproduce it)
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
ccStrPart::~ccStrPart()
{
}

/*
================
ccPartCreate::~ccPartCreate
================
*/
ccPartCreate::~ccPartCreate()
{
}

/*
================
ccStrPart::Ctrl
================
*/
int ccStrPart::Ctrl()
{
    return 1;
}

/*
================
ccPartCreate::Ctrl
================
*/
int ccPartCreate::Ctrl()
{
    return 1;
}

/*
================
ccSetStreamDemoNote
================
*/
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

/*
================
ccGetStreamDemoMsg
================
*/
int ccGetStreamDemoMsg()
{
    int value;

    value = eventMsg;
    eventMsg = -2;
    return value;
}

/*
================
Func_str8000
================
*/
#ifdef NON_MATCHING // 00184460 Func_str8000__FP6ccTscb MATCH-PENDING: R17, pass-through helpers ccGetDemoStream, ccFramesLeft, ccBufferSampling_sc::Layer (byte exact)
static void Func_str8000( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = ccGetDemoStream( tscb );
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
                tim = ccFramesLeft( ccs->frameEnd, ccs->frameNow );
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
#ifdef NON_MATCHING // 00185170 Func_str8800__FP6ccTscb MATCH-PENDING: R17, pass-through helpers ccGetDemoStream, ccFramesLeft, ccBufferSampling_sc::Layer (byte exact)
static void Func_str8800( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = ccGetDemoStream( tscb );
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
                    bs->Reflex( 1.005f, 0x60808080 );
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
            case 999:
                tim = ccFramesLeft( ccs->frameEnd, ccs->frameNow );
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
Func_str9001sub
================
*/
#ifdef NON_MATCHING // 00185e30 Func_str9001sub__FUiP15ccStrEffectCtrlP8ccStream MATCH-PENDING: R17, pass-through helpers ccFramesLeft (byte exact)
static void Func_str9001sub( unsigned int eventExNoteParam, ccStrEffectCtrl *ectrl, ccStream *ccs )
{
    unsigned int tim;

    switch ( eventExNoteParam )
    {
    default:
        switch ( eventExNoteParam % 10 )
        {
        case 1:
            ectrl->rn->Start();
            break;
        case 2:
            ectrl->rn->Stop();
            break;
        case 3:
            ectrl->br->Start();
            break;
        case 4:
            ectrl->br->Stop();
            break;
        case 5:
            ectrl->bs->Reflex( 1.0f, 0x48808080 );
            ectrl->bs->SetFadeOut( 60 );
            break;
        case 6:
            ectrl->bs->StartFadeOut();
            break;
        case 7:
            ectrl->fd->Fade( 1, 0xffffff, 0x80ffffff );
            break;
        case 8:
            ectrl->fd->Fade( 1, 0x80ffffff, 0xffffff );
            break;
        }
        break;
    case 999:
        tim = ccFramesLeft( ccs->frameEnd, ccs->frameNow );
        ectrl->fd->Fade( tim, 0xffffff, 0x80ffffff );
        break;
    }
}
#endif

/*
================
Func_str9001
================
*/
#ifdef NON_MATCHING // 00186210 Func_str9001__FP6ccTscb MATCH-PENDING: R17, pass-through helpers ccGetDemoStream, ccBufferSampling_sc::Layer (byte exact)
static void Func_str9001( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;

    ccs = ccGetDemoStream( tscb );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records these four; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            Func_str9001sub( eventExNoteParam, ectrl, ccs );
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
Func_str9000
================
*/
#ifdef NON_MATCHING // 00186af0 Func_str9000__FP6ccTscb OPEN: 42 of 1015 words, control flow: retail lays BossSkillName's one zeroing block before the test of the game's status (a goto in the constructor does; no plain condition found), and float loads out of order; also R17 pass-through helpers
static void Func_str9000( ccTscb *tscb )
{
    ccStream *ccs;
    ccView *view;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = ccGetDemoStream( tscb );
    view = ccs->defaultLayer->view;
    view->SetFrame( 0.0f, 30.0f, 512.0f, 324.0f, 256.0f, 162.0f, 1.0f, 0.84375f );
    ccs->drawEnv->SetFog( 1500.0f, 12000.0f, 0.0f, 70.0f, 0x1e1e1e );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    ectrl->bsn = new BossSkillName( 0 );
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
                    bs->Reflex( 1.01f, 0x50808080 );
                    bs->SetFadeOut( 15 );
                    break;
                case 6:
                    bs->StartFadeOut();
                    break;
                case 7:
                    fd->Fade( 1, 0xffffff, 0x80ffffff );
                    break;
                case 8:
                    fd->Fade( 1, 0x80ffffff, 0xffffff );
                    break;
                }
                break;
            case 989:
                fd->Fade( 4, 0xffffff, 0x80ffffff );
                break;
            case 910:
                fd->Fade( 12, 0x80ffffff, 0xffffff );
                break;
            case 999:
                tim = ccFramesLeft( ccs->frameEnd, ccs->frameNow );
                fd->Fade( tim, 0xffffff, 0x80ffffff );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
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
Func_str7100
================
*/
#ifdef NON_MATCHING // 00187ad0 Func_str7100__FP6ccTscb MATCH-PENDING: R17, pass-through helpers ccGetDemoStream, ccBufferSampling_sc::Layer (byte exact)
static void Func_str7100( ccTscb *tscb )
{
    ccStream *ccs;
    int ccsnum;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;

    ccs = ccGetDemoStream( tscb );
    ccsnum = ccs->ccsName[4] - '0';
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd; // the debug info records it; nothing reads it
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam % 10 )
            {
            case 5:
                // the original's two branches ask for the same reflection
                if ( ccsnum == 2 )
                {
                    bs->Reflex( 1.015f, 0x50808080 );
                }
                else
                {
                    bs->Reflex( 1.015f, 0x50808080 );
                }
                break;
            case 6:
                bs->Stop();
                break;
            case 3:
                br->flag = 1;
                break;
            case 4:
                br->flag = 0;
                break;
            case 1:
                rn->Start();
                break;
            case 2:
                rn->Stop();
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
Func_str0001
================
*/
#ifdef NON_MATCHING // 001885d0 Func_str0001__FP6ccTscb OPEN: 23 of 850 words, register/schedule: the inlined ccBufferShade_sc::Exec has sd and i in each other's saved registers; also R17 pass-through helpers
static void Func_str0001( ccTscb *tscb )
{
    static float fogt[2] __attribute__( ( section( ".data" ) ) ) = { 7500.0f, 20000.0f };
    static char *fogOffObj[5] = {
        "OBJ_se1_6bac1", "OBJ_se1_6clo1_1", "OBJ_se1_6clo1_2",
        "OBJ_se1_6moo1", ""
    };
    ccStream *ccs;
    ccObj *obj;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = ccGetDemoStream( tscb );
    obj = (ccObj *)ccs->GetSubstAdrsF( "OBJ_se1_6flo1", 0 );
    obj->SetRenderState( CC_RENDER_STATE_TYPE( 1 ), 0 );
    ccSetStreamFogSw( ccs, fogOffObj, 0 );
    ccs->drawEnv->SetFog( fogt[0], fogt[1], 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br; // the debug info records it; nothing reads it
    bs->layer = (ccLayer *)ccs->GetSubstAdrsF( "LYR_jm", 0 );
    bs->Reflex( 1.015f, 0x58808080 );
    fd->Fade( 30, 0x80000000, 0 );
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 5:
                bs->Reflex( 1.015f, 0x58808080 );
                break;
            case 15:
                bs->Reflex( 1.015f, 0x60808080 );
                break;
            case 6:
                bs->Reflex( 1.015f, 0x50808080 );
                break;
            case 11:
                rn->Start();
                break;
            case 12:
                rn->Stop();
                break;
            case 999:
                tim = ccFramesLeft( ccs->frameEnd, ccs->frameNow );
                fd->Fade( tim, 0xffffff, 0x80ffffff );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}
#endif

/*
================
Func_str0150
================
*/
#ifdef NON_MATCHING // 00189320 Func_str0150__FP6ccTscb MATCH-PENDING: R17, pass-through helpers ccGetDemoStream, ccFramesLeft, ccBufferSampling_sc::Layer (byte exact)
static void Func_str0150( ccTscb *tscb )
{
    static char *fogObj0150[2] = { "OBJ_sfp7bac2", "" };
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccScFade_sc *fd;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = ccGetDemoStream( tscb );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ccs->drawEnv->SetFog( 1000.0f, 7500.0f, 0.0f, 85.0f, 0x144870 );
    ccSetStreamFogSw( ccs, fogObj0150, 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    fd = ectrl->fd;
    while ( !tscb->param[1] )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 500:
                ccTransferStrNote( eventExNote, 0, strEffLayer );
                break;
            case 899:
                tim = ccFramesLeft( ccs->frameEnd, ccs->frameNow );
                fd->Fade( tim, 0, 0x80000000 );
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
Func_str0300
================
*/
#ifdef NON_MATCHING // 00189e10 Func_str0300__FP6ccTscb MATCH-PENDING: R17, pass-through helpers ccGetDemoStream, ccFramesLeft, ccBufferSampling_sc::Layer (byte exact)
static void Func_str0300( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = ccGetDemoStream( tscb );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 55:
                bs->Reflex( 1.125f, 0x48808080 );
                break;
            case 75:
                bs->Reflex( 1.015f, 0x40808080 );
                break;
            case 999:
                tim = ccFramesLeft( ccs->frameEnd, ccs->frameNow );
                fd->Fade( tim, 0xffffff, 0x80ffffff );
                break;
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
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}
#endif

/*
================
Func_str0240
================
*/
#ifdef NON_MATCHING // 0018abb0 Func_str0240__FP6ccTscb MATCH-PENDING: R17, pass-through helpers ccGetDemoStream, ccFramesLeft, ccBufferSampling_sc::Layer (byte exact)
static void Func_str0240( ccTscb *tscb )
{
    ccStream *ccs;
    ccObj *kite;
    int hitRotCnt;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = ccGetDemoStream( tscb );
    // the debug info records it; nothing reads it
    kite = (ccObj *)ccs->GetSubstAdrsF( "OBJ_trall", 0 );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    hitRotCnt = 0;
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records rn, bs and br; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 610:
            case 611:
            case 600:
            case 601:
            case 602:
            case 603:
            case 604:
            case 605:
                ccHitMarkStrNote( eventExNote, hitRot0240[hitRotCnt++], strEffLayer );
                break;
            case 899:
                tim = ccFramesLeft( ccs->frameEnd, ccs->frameNow );
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}
#endif

/*
================
Func_str0250
================
*/
#ifdef NON_MATCHING // 0018b700 Func_str0250__FP6ccTscb MATCH-PENDING: R17, pass-through helpers ccGetDemoStream, ccFramesLeft, ccBufferSampling_sc::Layer (byte exact)
static void Func_str0250( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = ccGetDemoStream( tscb );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 5:
                bs->Reflex( 1.015f, 0x50808080 );
                bs->SetFadeOut( 15 );
                break;
            case 15:
                bs->Reflex( 1.03f, 0x40808080 );
                bs->SetFadeOut( 15 );
                break;
            case 25:
                bs->Reflex( 1.015f, 0x40808080 );
                break;
            case 900:
                fd->Fade( 10, 0x80ffffff, 0xffffff );
                break;
            case 910:
            case 920:
            case 930:
                bs->Reflex( 1.0f, 0.4f * PI / 180.0f, 0x50808080 );
                fd->Fade( 10, 0x80ffffff, 0xffffff );
                break;
            case 940:
                bs->Stop();
                fd->Fade( 10, 0x80ffffff, 0xffffff );
                break;
            case 989:
                tim = ccFramesLeft( ccs->frameEnd, ccs->frameNow );
                fd->Fade( tim, 0xffffff, 0x80ffffff );
                break;
            case 601:
                ccHitMarkStrNote( eventExNote, hitRot0250[0], strEffLayer );
                break;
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
                    br->Start();
                    break;
                case 4:
                    br->Stop();
                    break;
                case 6:
                    bs->StartFadeOut();
                    break;
                }
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}
#endif

/*
================
Func_str0570
================
*/
#ifdef NON_MATCHING // 0018c780 Func_str0570__FP6ccTscb OPEN: 27 of 1047 words, register/schedule: sd and i of the inlined ccBufferShade_sc::Exec swapped, and one float load order (uninit set 9 fixes that one); also R17 pass-through helpers
static void Func_str0570( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = ccGetDemoStream( tscb );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        if ( ccs->frameNow == 1455 )
        {
            fd->Fade( 10, 0x80ffffff, 0xffffff );
        }
        if ( ccs->frameNow == 1470 )
        {
            fd->Delete();
        }
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 15:
                bs->Reflex( 1.001f, 0x61808080 );
                break;
            case 25:
                bs->Reflex( 1.001f, 0x61808080 );
                bs->SetFadeOut( 64 );
                break;
            case 45:
                bs->Reflex( 1.015f, 0x40808080 );
                break;
            case 55:
                bs->Reflex( 1.015f, 0x40808080 );
                bs->SetFadeOut( 32 );
                break;
            case 999:
                tim = ccFramesLeft( ccs->frameEnd, ccs->frameNow );
                fd->Fade( tim, 0xffffff, 0x80ffffff );
                break;
            case 500:
                ccTransferStrNote( eventExNote, 0, strEffLayer );
                break;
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
                    bs->StartFadeOut();
                    break;
                case 7:
                    fd->Fade( 1, 0xffffff, 0x80ffffff );
                    break;
                case 8:
                    fd->Fade( 1, 0x80ffffff, 0xffffff );
                    break;
                }
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}
#endif

/*
================
ccObjPart0580::Ctrl
================
*/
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

/*
================
ccObjPartCreate0580::Ctrl
================
*/
inline void ccObjPartCreate0580::SetRock( ccObjPart0580 *op, float *scale )
{
    int n;

    n = rand() % 3;
    scale[0] = scale[1] = scale[2] = rockScaleTbl[n];
    sceVu0CopyVector( op->scale, scale );
    op->obj.Init( chunk[n], 0, 0 );
}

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
    float opa = 0.0f; // the debug info records it; nothing reads it
    int num;
    int i;
    ccObjPart0580 *op;
    S *s;

    if ( coord && param )
    {
        birthCnt1 = birthNum1 + ( birthCnt1 & 0xfff );
        birthCnt2 = birthNum2 + ( birthCnt2 & 0xfff );
        rnum = ccRandInt( birthCnt2 >> 12 );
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
            SetRock( op, s->v0 );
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

/*
================
ccEffPart0580::Ctrl
================
*/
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

/*
================
ccEffPart0580::Create
================
*/
void ccEffPart0580::Create( ccStrPartGrp *grp, ccEffChunk *chunk, ccCoord *coord, ccEffPartParam0580 *param )
{
    class S
    {
    public:
        sceVu0FMATRIX m0;
        sceVu0FVECTOR v0;
    };

    float opa = 0.0f; // the debug info records it; nothing reads it
    int num;
    int i;
    ccEffPart0580 *pt;
    S *s;

    if ( coord && param )
    {
        s = (S *)ccSpadAlloc( sizeof( S ) );
        num = param->birthNum + ccRandInt( param->birthNum2 );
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

/*
================
Func_str0580
================
*/
#ifdef NON_MATCHING // 0018e340 Func_str0580__FP6ccTscb OPEN: 102 of 2136 words, register/schedule: evobj and part, and sd and i of the inlined Exec, in each other's saved registers; argument order of GetChunkAdrs (the result's constructor belongs in syshelper.h) and of ccEffPart0580::Create; one float load order; also R17 pass-through helpers
static void Func_str0580( ccTscb *tscb )
{
    ccStream *ccs;
    ccStream *ccse;
    ccEffChunk *smeff;
    ccObjChunk *rockChunk[4];
    int i;
    ccStrPartGrp *part;
    ccEventObj *evobj;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccBufferShade_sc *sd;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;

    ccs = ccGetDemoStream( tscb );
    ccse = ccGetStreamCcs( "str0580e" );
    smeff = (ccEffChunk *)ccse->GetChunkAdrsF( "EFF_x001", 0 );
    {
        ccStrChunkSearch res( 64 );
        int i; // the chunks'


        ccse->GetChunkAdrs( "OBJ_se1_6ro*", &res );
        ccASSERT( res.num == 4 );
        for ( i = 0; i < 4; i++ )
        {
            rockChunk[i] = (ccObjChunk *)res.tbl[i].adrs;
        }
    }
    ccs->defaultLayer->view->divZ = 2000.0f;
    evobj = new ccEventObj( ccs, eventObjTbl_0580 );
    part = new ccStrPartGrp;
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    sd = ectrl->sd; // the debug info records it; nothing reads it
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        switch ( ccs->frameNow )
        {
        case 1500:
        case 1575:
        case 1630:
        case 1664:
        case 1682:
        case 1694:
        case 1706:
        case 1718:
        case 1730:
        case 1741:
            bs->Reflex( 1.0f, 0x4c808080 );
            bs->oy = 0.16f;
            break;
        case 1565:
        case 1592:
        case 1640:
        case 1670:
        case 1685:
        case 1697:
        case 1709:
        case 1721:
        case 1733:
        case 1744:
            bs->StartFadeOut();
            break;
        }
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            if ( eventExNoteParam >= 500 && eventExNoteParam <= 610 )
            {
                if ( evobj->SetObj( eventExNoteParam ) )
                {
                    switch ( evobj->tbl->type )
                    {
                    case 0:
                        ccEffPart0580::Create(
                            part, smeff, evobj->coord,
                            (ccEffPartParam0580 *)evobj->tbl->param );
                        break;
                    case 1:
                        ccObjPartCreate0580::Create(
                            part, rockChunk, evobj->coord,
                            (ccObjPartParam0580 *)evobj->tbl->param );
                        break;
                    case 2:
                        ccEffPart0580::Create(
                            part, smeff, evobj->coord,
                            ( (ccPartParam0580 *)evobj->tbl->param )->param0 );
                        ccObjPartCreate0580::Create(
                            part, rockChunk, evobj->coord,
                            ( (ccPartParam0580 *)evobj->tbl->param )->param1 );
                        break;
                    }
                }
            }
            else
            {
                switch ( eventExNoteParam )
                {
                case 999:
                    fd->Fade( 30, 0xffffff, 0x80ffffff );
                    break;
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
                        br->Start();
                        break;
                    case 4:
                        br->Stop();
                        break;
                    case 5:
                        bs->Reflex( 1.0f, 0x4c808080 );
                        bs->oy = 0.16f;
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
                    case 0:
                        break;
                    }
                    break;
                }
            }
        }
        ccLayer::active = ccs->defaultLayer;
        part->Ctrl();
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    eventExTscb2 = tscb;
    bs->Stop();
    ectrl->Exec();
    tscb->Breath( 1 );
    delete part;
    delete evobj;
    while ( tscb->param[1] != 2 )
    {
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    for ( i = 0; i < 3; i++ )
    {
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    delete ectrl;
    ccDeleteThread( tscb );
}
#endif

/*
================
Func_str0581
================
*/
#ifdef NON_MATCHING // 001904a0 Func_str0581__FP6ccTscb OPEN: 30 of 1364 words, register/schedule: sd and i of the inlined ccBufferShade_sc::Exec swapped, one float load order, and the order of ccEffPart0580::Create's arguments; also R17 pass-through helpers
static void Func_str0581( ccTscb *tscb )
{
    static char *fogOffObj[4] = {
        "EXT_se1_6bac1", "EXT_se1_6clo1_1", "EXT_se1_6clo1_2", ""
    };
    ccStream *ccs;
    ccStream *ccse;
    ccEffChunk *smeff;
    ccEventObj *evobj;
    ccStrPartGrp *part;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccBufferShade_sc *sd;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;

    ccs = ccGetDemoStream( tscb );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ccs->defaultLayer->view->divZ = 3000.0f;
    ccse = ccGetStreamCcs( "str0580e" );
    smeff = (ccEffChunk *)ccse->GetChunkAdrsF( "EFF_x001", 0 );
    ccs->drawEnv->SetFog( 30000.0f, 50000.0f, 0 );
    ccSetStreamFogSw( ccs, fogOffObj, 0 );
    evobj = new ccEventObj( ccs, eventObjTbl_0581 );
    part = new ccStrPartGrp;
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    sd = ectrl->sd;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        ccs->drawEnv->SetFog( str0581Fog[0], str0581Fog[1], 0 );
        switch ( ccs->frameNow )
        {
        case 1050:
            bs->Reflex( 1.005f, 0x58808080 );
            break;
        case 1155:
            bs->Stop();
            break;
        case 2:
            break;
        }
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            if ( eventExNoteParam >= 600 && eventExNoteParam <= 610 )
            {
                if ( evobj->SetObj( eventExNoteParam ) )
                {
                    switch ( evobj->tbl->type )
                    {
                    case 0:
                        ccEffPart0580::Create(
                            part, smeff, evobj->coord,
                            (ccEffPartParam0580 *)evobj->tbl->param );
                        break;
                    }
                }
            }
            else
            {
                switch ( eventExNoteParam )
                {
                case 699:
                    ccTransferStrNote( eventExNote, 17, strEffLayer );
                    break;
                case 900:
                    fd->Fade( 45, 0x80ffffff, 0xffffff );
                    break;
                case 901:
                case 902:
                case 903:
                case 904:
                    fd->Fade( 5, 0x80ffffff, 0xffffff );
                    break;
                case 899:
                    fd->Fade( 30, 0, 0x80000000 );
                    break;
                case 55:
                    sd->Start();
                    bs->Reflex( 1.01f, 0x50808080 );
                    bs->z = 1000.0f;
                    break;
                case 56:
                    sd->Stop();
                    bs->Stop();
                    break;
                case 65:
                    bs->Reflex( 1.005f, 0x40808080 );
                    bs->SetFadeOut( 15 );
                    break;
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
                        br->Start();
                        break;
                    case 4:
                        br->Stop();
                        break;
                    case 5:
                        bs->Reflex( 1.02f, 0x40808080 );
                        break;
                    case 6:
                        bs->StartFadeOut();
                        break;
                    case 7:
                        fd->Fade( 1, 0xffffff, 0x80ffffff );
                        break;
                    case 8:
                        fd->Fade( 1, 0x80ffffff, 0xffffff );
                        break;
                    case 0:
                        break;
                    }
                    break;
                }
            }
        }
        ccLayer::active = ccs->defaultLayer;
        part->Ctrl();
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    tscb->Breath( 1 );
    delete part;
    delete evobj;
    delete ectrl;
    ccDeleteThread( tscb );
}
#endif

/*
================
Func_str0090
================
*/
#ifdef NON_MATCHING // 001919f0 Func_str0090__FP6ccTscb MATCH-PENDING: R17, pass-through helpers ccGetDemoStream, ccBufferSampling_sc::Layer (byte exact)
static void Func_str0090( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;

    ccs = ccGetDemoStream( tscb );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records rn, fd and br; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    ccs->drawEnv->SetFog( 200.0f, 7000.0f, 0x141e00 );
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 5:
            case 15:
                bs->Reflex( 1.001f, 0x6c808080 );
                break;
            case 6:
            case 16:
                bs->StartFadeOut();
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}
#endif

/*
================
Func_str0301
================
*/
#ifdef NON_MATCHING // 001923b0 Func_str0301__FP6ccTscb MATCH-PENDING: R17, pass-through helpers ccGetDemoStream, ccFramesLeft, ccBufferSampling_sc::Layer (byte exact)
static void Func_str0301( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccScFade_sc *fd;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = ccGetDemoStream( tscb );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    fd = ectrl->fd;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 601:
                ccHitMarkStrNote( eventExNote, hitRot0301[0], strEffLayer );
                break;
            case 899:
                tim = ccFramesLeft( ccs->frameEnd, ccs->frameNow );
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}
#endif

/*
================
Func_str0350
================
*/
#ifdef NON_MATCHING // 00192e80 Func_str0350__FP6ccTscb MATCH-PENDING: R17, pass-through helpers ccGetDemoStream, ccFramesLeft, ccBufferSampling_sc::Layer (byte exact)
static void Func_str0350( ccTscb *tscb )
{
    static char *fogOffObj[2] = { "OBJ_sfp7bac2", "" };
    ccScFade_sc *fd;
    ccStrEffectCtrl *ectrl;
    ccStream *ccs;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = ccGetDemoStream( tscb );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    fd = ectrl->fd;
    ccs->drawEnv->SetFog( 1000.0f, 7500.0f, 0.0f, 85.0f, 0x144870 );
    ccSetStreamFogSw( ccs, fogOffObj, 0 );
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 899:
                tim = ccFramesLeft( ccs->frameEnd, ccs->frameNow );
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}
#endif

/*
================
Func_str0305
================
*/
#ifdef NON_MATCHING // 001938d0 Func_str0305__FP6ccTscb MATCH-PENDING: R17, pass-through helpers ccGetDemoStream, ccFramesLeft, ccBufferSampling_sc::Layer (byte exact)
static void Func_str0305( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = ccGetDemoStream( tscb );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records rn and br; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 5:
                bs->Reflex( 1.001f, 0x40808080 );
                bs->SetFadeOut( 20 );
                break;
            case 6:
                bs->StartFadeOut();
                break;
            case 500:
                ccTransferStrNote( eventExNote, 0, strEffLayer );
                break;
            case 899:
                tim = ccFramesLeft( ccs->frameEnd, ccs->frameNow );
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}
#endif

/*
================
Func_str0110
================
*/
#ifdef NON_MATCHING // 00194410 Func_str0110__FP6ccTscb MATCH-PENDING: R17, pass-through helpers ccGetDemoStream, ccBufferSampling_sc::Layer (byte exact)
static void Func_str0110( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;

    ccs = ccGetDemoStream( tscb );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    ccs->drawEnv->SetFog( 200.0f, 7000.0f, 0x141e00 );
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 5:
                bs->Reflex( 1.015f, 0x40808080 );
                bs->SetExecTime( 10 );
                bs->SetFadeOut( 15 );
                break;
            case 15:
                bs->Reflex( 1.04f, 0x66808080 );
                bs->SetExecTime( 44 );
                bs->SetFadeOut( 32 );
                break;
            case 16:
                bs->StartFadeOut();
                break;
            case 25:
                bs->Reflex( 1.02f, 0x40808080 );
                break;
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
                    ccs->drawEnv->SetFog( 0.0f, 0.0f, 0.0f, 0.0f, 0 );
                    br->Start();
                    break;
                case 4:
                    br->Stop();
                    break;
                case 6:
                    bs->StartFadeOut();
                    break;
                }
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}
#endif

/*
================
Func_str0120
================
*/
#ifdef NON_MATCHING // 001950b0 Func_str0120__FP6ccTscb MATCH-PENDING: R17, pass-through helpers ccGetDemoStream, ccBufferSampling_sc::Layer (byte exact)
static void Func_str0120( ccTscb *tscb )
{
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    int hitRotCntA;
    int hitRotCntB;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;

    ccs = ccGetDemoStream( tscb );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn;
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    hitRotCntA = 0;
    hitRotCntB = 0;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 999:
                fd->Fade( 9, 0xffffff, 0x80ffffff );
                break;
            case 899:
                fd->Fade( 1, 0x80000000, 0x80000000 );
                break;
            case 800:
                fd->Fade( 10, 0x80ffffff, 0xffffff );
                break;
            case 601:
            case 602:
            case 603:
                ccHitMarkStrNote( eventExNote, hitRot0120a[hitRotCntA++],
                                  strEffLayer );
                break;
            case 610:
            case 611:
            case 612:
            case 613:
            case 614:
                ccHitMarkStrNote( eventExNote, hitRot0120a[hitRotCntB++],
                                  strEffLayer );
                bs->Reflex( 1.02f, 0x60808080 );
                bs->SetExecTime( 2 );
                bs->SetFadeOut( 10 );
                break;
            case 5:
                bs->Reflex( 1.04f, 0x66808080 );
                bs->SetExecTime( 24 );
                bs->SetFadeOut( 32 );
                break;
            case 12:
                ccs->defaultLayer->view->divZ = 500.0f;
                rn->Stop();
                break;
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
                    br->Start();
                    break;
                case 4:
                    br->Stop();
                    break;
                case 5:
                    bs->Reflex( 1.03f, 0x30808080 );
                    break;
                case 6:
                    bs->Stop();
                    break;
                }
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}
#endif

/*
================
Func_str0130
================
*/
#ifdef NON_MATCHING // 001961c0 Func_str0130__FP6ccTscb MATCH-PENDING: R17, pass-through helpers ccGetDemoStream, ccFramesLeft, ccBufferSampling_sc::Layer (byte exact)
static void Func_str0130( ccTscb *tscb )
{
    ccStream *ccs;
    ccView *view;
    ccStrEffectCtrl *ectrl;
    ccRasterNoizeSDM_sc *rn;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccBufferReverce_sc *br;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = ccGetDemoStream( tscb );
    view = ccs->defaultLayer->view;
    view->SetFrame( 0.0f, 48.0f, 512.0f, 288.0f, 256.0f, 192.0f, 0.75f, 0.75f );
    ectrl = new ccStrEffectCtrl( ccs );
    rn = ectrl->rn; // the debug info records rn and br; nothing reads them
    fd = ectrl->fd;
    bs = ectrl->bs;
    br = ectrl->br;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 899:
                tim = ccFramesLeft( ccs->frameEnd, ccs->frameNow );
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    bs->Stop();
    view->SetFrame( 0.0f, 0.0f, 512.0f, 384.0f, 256.0f, 192.0f, 1.0f, 1.0f );
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}
#endif

/*
================
Func_str0610
================
*/
#ifdef NON_MATCHING // 00196c00 Func_str0610__FP6ccTscb MATCH-PENDING: R17, pass-through helpers ccGetDemoStream, ccFramesLeft, ccBufferSampling_sc::Layer (byte exact)
static void Func_str0610( ccTscb *tscb )
{
    static char *fogObj0610[2] = { "OBJ_sfp7bac2", "" };
    ccStream *ccs;
    ccStrEffectCtrl *ectrl;
    ccScFade_sc *fd;
    ccBufferSampling_sc *bs;
    ccAnmNote *eventExNote;
    unsigned int eventExNoteParam;
    unsigned int tim;

    ccs = ccGetDemoStream( tscb );
    if ( strEffLayer )
    {
        strEffLayer->view = ccs->defaultLayer->view;
    }
    ccs->drawEnv->SetFog( 1000.0f, 7500.0f, 0.0f, 85.0f, 0x144870 );
    ccSetStreamFogSw( ccs, fogObj0610, 0 );
    ectrl = new ccStrEffectCtrl( ccs );
    fd = ectrl->fd;
    bs = ectrl->bs;
    while ( !tscb->param[1] && ( ccs->state & 0x40 ) )
    {
        while ( ( eventExNote = ccGetEventExNote( eventExNoteParam ) ) != 0 )
        {
            switch ( eventExNoteParam )
            {
            case 500:
                ccTransferStrNote( eventExNote, 0, strEffLayer );
                break;
            case 510:
                ccTransferStrNote( eventExNote, 17, strEffLayer );
                break;
            case 5:
                bs->Reflex( 1.01f, 0x40808080 );
                bs->SetFadeOut( 10 );
                break;
            case 6:
                bs->StartFadeOut();
                break;
            case 899:
                fd->Fade( 30, 0, 0x80000000 );
                break;
            case 800:
                fd->Fade( 20, 0x80000000, 0 );
                break;
            case 889:
                tim = ccFramesLeft( ccs->frameEnd, ccs->frameNow );
                fd->Fade( tim, 0, 0x80000000 );
                break;
            }
        }
        ectrl->Exec();
        tscb->Breath( 1 );
    }
    tscb->Breath( 1 );
    delete ectrl;
    ccDeleteThread( tscb );
}
#endif

/*
================
ccInitStreamDemoThread
================
*/
void ccInitStreamDemoThread()
{
    eventExTscb = 0;
}

/*
================
ccEndStreamDemoThread
================
*/
void ccEndStreamDemoThread()
{
    if ( eventExTscb )
    {
        eventExTscb->param[1] = 1;
        eventExTscb = 0;
    }
}

/*
================
ccSetStreamDemoThread
================
*/
#ifdef NON_MATCHING // 001979c0 ccSetStreamDemoThread__FP8ccStream OPEN: 21 of 121 words, size or frame: retail keeps the character tested in a1 and loads the table's name after the call; not closed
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
    funcTbl = StreamDemoFuncTbl;
    while ( 1 )
    {
        if ( !funcTbl->ccsName[0] )
        {
            return;
        }
        if ( !strcmp( funcTbl->ccsName, ccsName ) )
        {
            break;
        }
        funcTbl++;
    }
    if ( funcTbl->func )
    {
        eventExTscb = ccStartThread( (void (*)( void * ))funcTbl->func, 96, 2048 );
        eventExTscb->name = funcTbl->ccsName;
        eventExTscb->param[0] = (int)ccs;
        eventExTscb->param[1] = 0;
    }
}
#endif


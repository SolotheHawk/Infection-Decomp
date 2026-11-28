// sce.h -- SCE library declarations, reconstructed from retail debug info (no SDK headers available)
//
// Bootstrapped from the retail debug info by tools/src/headergen.c; maintained by hand from here.

// The debug info doesn't record class vs struct: plain data is written struct, the rest class;
// member access isn't recorded either, so everything is public.

#ifndef SCE_H
#define SCE_H

// eetypes.h: MW records every 128-bit integer with one debug type; SCE's name for it
typedef unsigned int u_long128 __attribute__( ( mode( TI ) ) );

// libvu0.h: the VU vector and matrix types, 16-byte aligned; the debug info records them
// as plain arrays, the retail layouts show the alignment
typedef int   sceVu0IVECTOR[4] __attribute__( ( aligned( 16 ) ) );
typedef float sceVu0FVECTOR[4] __attribute__( ( aligned( 16 ) ) );
typedef float sceVu0FMATRIX[4][4] __attribute__( ( aligned( 16 ) ) );
typedef int   sceVu0IMATRIX[4][4] __attribute__( ( aligned( 16 ) ) );

struct _sceDmaTag;
struct sceCslBuffCtx;
struct sceCslBuffGrp;

union sceGsTexa
{   // size 0x8
    unsigned long TA0 : 8;                       // 0x00
    unsigned long pad08 : 7;                     // 0x00
    unsigned long AEM : 1;                       // 0x00
    unsigned long pad16 : 16;                     // 0x00
    unsigned long TA1 : 8;                       // 0x00
    unsigned long pad40 : 24;                     // 0x00
};

union sceGsTest
{   // size 0x8
    unsigned long ATE : 1;                       // 0x00
    unsigned long ATST : 3;                      // 0x00
    unsigned long AREF : 8;                      // 0x00
    unsigned long AFAIL : 2;                     // 0x00
    unsigned long DATE : 1;                      // 0x00
    unsigned long DATM : 1;                      // 0x00
    unsigned long ZTE : 1;                       // 0x00
    unsigned long ZTST : 2;                      // 0x00
    unsigned long pad19 : 45;                     // 0x00
};

union sceGsMiptbp1
{   // size 0x8
    unsigned long TBP1 : 14;                      // 0x00
    unsigned long TBW1 : 6;                      // 0x00
    unsigned long TBP2 : 14;                      // 0x00
    unsigned long TBW2 : 6;                      // 0x00
    unsigned long TBP3 : 14;                      // 0x00
    unsigned long TBW3 : 6;                      // 0x00
    unsigned long pad60 : 4;                     // 0x00
};

struct _sceDmaTag
{   // size 0x10
    unsigned short qwc;                          // 0x00
    unsigned char mark;                          // 0x02
    unsigned char id;                            // 0x03
    _sceDmaTag *next;                            // 0x04
    unsigned int p[2];                           // 0x08
};

union tD_CHCR
{   // size 0x4
    unsigned int DIR : 1;                        // 0x00
    unsigned int p0 : 1;                         // 0x00
    unsigned int MOD : 2;                        // 0x00
    unsigned int ASP : 2;                        // 0x00
    unsigned int TTE : 1;                        // 0x00
    unsigned int TIE : 1;                        // 0x00
    unsigned int STR : 1;                        // 0x00
    unsigned int p1 : 7;                         // 0x00
    unsigned int TAG : 16;                        // 0x00
};

struct sceDmaChan
{   // size 0x90
    tD_CHCR chcr;                                // 0x00
    unsigned int p0[3];                          // 0x04
    void *madr;                                  // 0x10
    unsigned int p1[3];                          // 0x14
    unsigned int qwc;                            // 0x20
    unsigned int p2[3];                          // 0x24
    _sceDmaTag *tadr;                            // 0x30
    unsigned int p3[3];                          // 0x34
    void *as0;                                   // 0x40
    unsigned int p4[3];                          // 0x44
    void *as1;                                   // 0x50
    unsigned int p5[3];                          // 0x54
    unsigned int p6[4];                          // 0x60
    unsigned int p7[4];                          // 0x70
    void *sadr;                                  // 0x80
    unsigned int p8[3];                          // 0x84
};

struct tGS_BGCOLOR
{   // size 0x8
    unsigned int R : 8;                          // 0x00
    unsigned int G : 8;                          // 0x00
    unsigned int B : 8;                          // 0x00
    unsigned int p0 : 8;                         // 0x00
    unsigned int p1;                             // 0x04
};

union sceGsScissor
{   // size 0x8
    unsigned long SCAX0 : 11;                     // 0x00
    unsigned long pad11 : 5;                     // 0x00
    unsigned long SCAX1 : 11;                     // 0x00
    unsigned long pad27 : 5;                     // 0x00
    unsigned long SCAY0 : 11;                     // 0x00
    unsigned long pad43 : 5;                     // 0x00
    unsigned long SCAY1 : 11;                     // 0x00
    unsigned long pad59 : 5;                     // 0x00
};

union sceGsUv
{   // size 0x8
    unsigned long U : 14;                         // 0x00
    unsigned long pad14 : 2;                     // 0x00
    unsigned long V : 14;                         // 0x00
    unsigned long pad30 : 34;                     // 0x00
};

union sceGsTrxreg
{   // size 0x8
    unsigned long RRW : 12;                       // 0x00
    unsigned long pad12 : 20;                     // 0x00
    unsigned long RRH : 12;                       // 0x00
    unsigned long pad44 : 20;                     // 0x00
};

union sceGsPabe
{   // size 0x8
    unsigned long PABE : 1;                      // 0x00
    unsigned long pad01 : 63;                     // 0x00
};

struct tGS_DISPLAY2
{   // size 0x8
    unsigned int DX : 12;                         // 0x00
    unsigned int DY : 11;                         // 0x00
    unsigned int MAGH : 4;                       // 0x00
    unsigned int MAGV : 2;                       // 0x00
    unsigned int p0 : 3;                         // 0x00
    unsigned int DW : 12;                         // 0x04
    unsigned int DH : 11;                         // 0x04
    unsigned int p1 : 9;                         // 0x04
};

union sceGsXyz
{   // size 0x8
    unsigned long X : 16;                         // 0x00
    unsigned long Y : 16;                         // 0x00
    unsigned long Z : 32;                         // 0x00
};

union sceGsXyoffset
{   // size 0x8
    unsigned long OFX : 16;                       // 0x00
    unsigned long pad16 : 16;                     // 0x00
    unsigned long OFY : 16;                       // 0x00
    unsigned long pad48 : 16;                     // 0x00
};

union sceGsBitbltbuf
{   // size 0x8
    unsigned long SBP : 14;                       // 0x00
    unsigned long pad14 : 2;                     // 0x00
    unsigned long SBW : 6;                       // 0x00
    unsigned long pad22 : 2;                     // 0x00
    unsigned long SPSM : 6;                      // 0x00
    unsigned long pad30 : 2;                     // 0x00
    unsigned long DBP : 14;                       // 0x00
    unsigned long pad46 : 2;                     // 0x00
    unsigned long DBW : 6;                       // 0x00
    unsigned long pad54 : 2;                     // 0x00
    unsigned long DPSM : 6;                      // 0x00
    unsigned long pad62 : 2;                     // 0x00
};

struct sceGifTag
{   // size 0x10
    unsigned long NLOOP : 15;                     // 0x00
    unsigned long EOP : 1;                       // 0x00
    unsigned long pad16 : 16;                     // 0x00
    unsigned long id : 14;                        // 0x00
    unsigned long PRE : 1;                       // 0x00
    unsigned long PRIM : 11;                      // 0x00
    unsigned long FLG : 2;                       // 0x00
    unsigned long NREG : 4;                      // 0x00
    unsigned long REGS0 : 4;                     // 0x08
    unsigned long REGS1 : 4;                     // 0x08
    unsigned long REGS2 : 4;                     // 0x08
    unsigned long REGS3 : 4;                     // 0x08
    unsigned long REGS4 : 4;                     // 0x08
    unsigned long REGS5 : 4;                     // 0x08
    unsigned long REGS6 : 4;                     // 0x08
    unsigned long REGS7 : 4;                     // 0x08
    unsigned long REGS8 : 4;                     // 0x08
    unsigned long REGS9 : 4;                     // 0x08
    unsigned long REGS10 : 4;                    // 0x08
    unsigned long REGS11 : 4;                    // 0x08
    unsigned long REGS12 : 4;                    // 0x08
    unsigned long REGS13 : 4;                    // 0x08
    unsigned long REGS14 : 4;                    // 0x08
    unsigned long REGS15 : 4;                    // 0x08
};

union sceGsTrxpos
{   // size 0x8
    unsigned long SSAX : 11;                      // 0x00
    unsigned long pad11 : 5;                     // 0x00
    unsigned long SSAY : 11;                      // 0x00
    unsigned long pad27 : 5;                     // 0x00
    unsigned long DSAX : 11;                      // 0x00
    unsigned long pad43 : 5;                     // 0x00
    unsigned long DSAY : 11;                      // 0x00
    unsigned long DIR : 2;                       // 0x00
    unsigned long pad61 : 3;                     // 0x00
};

union sceGsTrxdir
{   // size 0x8
    unsigned long XDR : 2;                       // 0x00
    unsigned long pad02 : 62;                     // 0x00
};

struct sceGsLoadImage
{   // size 0x60
    sceGifTag giftag0;                           // 0x00
    sceGsBitbltbuf bitbltbuf;                    // 0x10
    long bitbltbufaddr;                          // 0x18
    sceGsTrxpos trxpos;                          // 0x20
    long trxposaddr;                             // 0x28
    sceGsTrxreg trxreg;                          // 0x30
    long trxregaddr;                             // 0x38
    sceGsTrxdir trxdir;                          // 0x40
    long trxdiraddr;                             // 0x48
    sceGifTag giftag1;                           // 0x50
};

union sceGsTex1
{   // size 0x8
    unsigned long LCM : 1;                       // 0x00
    unsigned long pad01 : 1;                     // 0x00
    unsigned long MXL : 3;                       // 0x00
    unsigned long MMAG : 1;                      // 0x00
    unsigned long MMIN : 3;                      // 0x00
    unsigned long MTBA : 1;                      // 0x00
    unsigned long pad10 : 9;                     // 0x00
    unsigned long L : 2;                         // 0x00
    unsigned long pad21 : 11;                     // 0x00
    unsigned long K : 12;                         // 0x00
    unsigned long pad44 : 20;                     // 0x00
};

struct tGS_DISPFB2
{   // size 0x8
    unsigned int FBP : 9;                        // 0x00
    unsigned int FBW : 6;                        // 0x00
    unsigned int PSM : 5;                        // 0x00
    unsigned int p0 : 12;                         // 0x00
    unsigned int DBX : 11;                        // 0x04
    unsigned int DBY : 11;                        // 0x04
    unsigned int p1 : 10;                         // 0x04
};

union sceGsFrame
{   // size 0x8
    unsigned long FBP : 9;                       // 0x00
    unsigned long pad09 : 7;                     // 0x00
    unsigned long FBW : 6;                       // 0x00
    unsigned long pad22 : 2;                     // 0x00
    unsigned long PSM : 6;                       // 0x00
    unsigned long pad30 : 2;                     // 0x00
    unsigned long FBMSK : 32;                     // 0x00
};

union sceGsPrim
{   // size 0x8
    unsigned long PRIM : 3;                      // 0x00
    unsigned long IIP : 1;                       // 0x00
    unsigned long TME : 1;                       // 0x00
    unsigned long FGE : 1;                       // 0x00
    unsigned long ABE : 1;                       // 0x00
    unsigned long AA1 : 1;                       // 0x00
    unsigned long FST : 1;                       // 0x00
    unsigned long CTXT : 1;                      // 0x00
    unsigned long FIX : 1;                       // 0x00
    unsigned long pad11 : 53;                     // 0x00
};

union sceGsZbuf
{   // size 0x8
    unsigned long ZBP : 9;                       // 0x00
    unsigned long pad09 : 15;                     // 0x00
    unsigned long PSM : 4;                       // 0x00
    unsigned long pad28 : 4;                     // 0x00
    unsigned long ZMSK : 1;                      // 0x00
    unsigned long pad33 : 31;                     // 0x00
};

struct tGS_SMODE2
{   // size 0x8
    unsigned int INT : 1;                        // 0x00
    unsigned int FFMD : 1;                       // 0x00
    unsigned int DPMS : 2;                       // 0x00
    unsigned int p0 : 28;                         // 0x00
    unsigned int p1;                             // 0x04
};

union sceGsFba
{   // size 0x8
    unsigned long FBA : 1;                       // 0x00
    unsigned long pad01 : 63;                     // 0x00
};

union sceGsPrmodecont
{   // size 0x8
    unsigned long AC : 1;                        // 0x00
    unsigned long pad01 : 63;                     // 0x00
};

union sceGsColclamp
{   // size 0x8
    unsigned long CLAMP : 1;                     // 0x00
    unsigned long pad01 : 63;                     // 0x00
};

union sceGsDthe
{   // size 0x8
    unsigned long DTHE : 1;                      // 0x00
    unsigned long pad01 : 63;                     // 0x00
};

struct sceGsDrawEnv1
{   // size 0x80
    sceGsFrame frame1;                           // 0x00
    unsigned long frame1addr;                    // 0x08
    sceGsZbuf zbuf1;                             // 0x10
    long zbuf1addr;                              // 0x18
    sceGsXyoffset xyoffset1;                     // 0x20
    long xyoffset1addr;                          // 0x28
    sceGsScissor scissor1;                       // 0x30
    long scissor1addr;                           // 0x38
    sceGsPrmodecont prmodecont;                  // 0x40
    long prmodecontaddr;                         // 0x48
    sceGsColclamp colclamp;                      // 0x50
    long colclampaddr;                           // 0x58
    sceGsDthe dthe;                              // 0x60
    long dtheaddr;                               // 0x68
    sceGsTest test1;                             // 0x70
    long test1addr;                              // 0x78
};

struct sceGsRgbaq
{   // size 0x8
    unsigned int R : 8;                          // 0x00
    unsigned int G : 8;                          // 0x00
    unsigned int B : 8;                          // 0x00
    unsigned int A : 8;                          // 0x00
    float Q;                                     // 0x04
};

struct tGS_PMODE
{   // size 0x8
    unsigned int EN1 : 1;                        // 0x00
    unsigned int EN2 : 1;                        // 0x00
    unsigned int CRTMD : 3;                      // 0x00
    unsigned int MMOD : 1;                       // 0x00
    unsigned int AMOD : 1;                       // 0x00
    unsigned int SLBG : 1;                       // 0x00
    unsigned int ALP : 8;                        // 0x00
    unsigned int p0 : 16;                         // 0x00
    unsigned int p1;                             // 0x04
};

struct sceGsTexflush
{   // size 0x8
    unsigned long pad00;                         // 0x00 (named so in the retail debug info)
};

struct sceGsFinish
{   // size 0x8
    unsigned long pad00;                         // 0x00 (named so in the retail debug info)
};

struct sceGsStoreImage
{   // size 0x70
    unsigned int vifcode[4];                     // 0x00
    sceGifTag giftag;                            // 0x10
    sceGsBitbltbuf bitbltbuf;                    // 0x20
    long bitbltbufaddr;                          // 0x28
    sceGsTrxpos trxpos;                          // 0x30
    long trxposaddr;                             // 0x38
    sceGsTrxreg trxreg;                          // 0x40
    long trxregaddr;                             // 0x48
    sceGsFinish finish;                          // 0x50
    long finishaddr;                             // 0x58
    sceGsTrxdir trxdir;                          // 0x60
    long trxdiraddr;                             // 0x68
};

union sceGsClamp
{   // size 0x8
    unsigned long WMS : 2;                       // 0x00
    unsigned long WMT : 2;                       // 0x00
    unsigned long MINU : 10;                      // 0x00
    unsigned long MAXU : 10;                      // 0x00
    unsigned long MINV : 10;                      // 0x00
    unsigned long MAXV : 10;                      // 0x00
    unsigned long pad44 : 20;                     // 0x00
};

union sceGsTex0
{   // size 0x8
    unsigned long TBP0 : 14;                      // 0x00
    unsigned long TBW : 6;                       // 0x00
    unsigned long PSM : 6;                       // 0x00
    unsigned long TW : 4;                        // 0x00
    unsigned long TH : 4;                        // 0x00
    unsigned long TCC : 1;                       // 0x00
    unsigned long TFX : 2;                       // 0x00
    unsigned long CBP : 14;                       // 0x00
    unsigned long CPSM : 4;                      // 0x00
    unsigned long CSM : 1;                       // 0x00
    unsigned long CSA : 5;                       // 0x00
    unsigned long CLD : 3;                       // 0x00
};

struct sceGsDispEnv
{   // size 0x28
    tGS_PMODE pmode;                             // 0x00
    tGS_SMODE2 smode2;                           // 0x08
    tGS_DISPFB2 dispfb;                          // 0x10
    tGS_DISPLAY2 display;                        // 0x18
    tGS_BGCOLOR bgcolor;                         // 0x20
};

struct sceGsClear
{   // size 0x60
    sceGsTest testa;                             // 0x00
    long testaaddr;                              // 0x08
    sceGsPrim prim;                              // 0x10
    long primaddr;                               // 0x18
    sceGsRgbaq rgbaq;                            // 0x20
    long rgbaqaddr;                              // 0x28
    sceGsXyz xyz2a;                              // 0x30
    long xyz2aaddr;                              // 0x38
    sceGsXyz xyz2b;                              // 0x40
    long xyz2baddr;                              // 0x48
    sceGsTest testb;                             // 0x50
    long testbaddr;                              // 0x58
};

struct sceGsDBuff
{   // size 0x230
    sceGsDispEnv disp[2];                        // 0x00
    sceGifTag giftag0;                           // 0x50
    sceGsDrawEnv1 draw0;                         // 0x60
    sceGsClear clear0;                           // 0xe0
    sceGifTag giftag1;                           // 0x140
    sceGsDrawEnv1 draw1;                         // 0x150
    sceGsClear clear1;                           // 0x1d0
};

union sceGsAlpha
{   // size 0x8
    unsigned long A : 2;                         // 0x00
    unsigned long B : 2;                         // 0x00
    unsigned long C : 2;                         // 0x00
    unsigned long D : 2;                         // 0x00
    unsigned long pad8 : 24;                      // 0x00
    unsigned long FIX : 8;                       // 0x00
    unsigned long pad40 : 24;                     // 0x00
};

union sceGsFogcol
{   // size 0x8
    unsigned long FCR : 8;                       // 0x00
    unsigned long FCG : 8;                       // 0x00
    unsigned long FCB : 8;                       // 0x00
    unsigned long pad24 : 40;                     // 0x00
};

struct sceCdlFILE
{   // size 0x24
    unsigned int lsn;                            // 0x00
    unsigned int size;                           // 0x04
    char name[16];                               // 0x08
    unsigned char date[8];                       // 0x18
    unsigned int flag;                           // 0x20
};

struct sceCdRMode
{   // size 0x4
    unsigned char trycount;                      // 0x00
    unsigned char spindlctrl;                    // 0x01
    unsigned char datapattern;                   // 0x02
    unsigned char pad;                           // 0x03 (named so in the retail debug info)
};

struct sceCdCLOCK
{   // size 0x8
    unsigned char stat;                          // 0x00
    unsigned char second;                        // 0x01
    unsigned char minute;                        // 0x02
    unsigned char hour;                          // 0x03
    unsigned char pad;                           // 0x04 (named so in the retail debug info)
    unsigned char day;                           // 0x05
    unsigned char month;                         // 0x06
    unsigned char year;                          // 0x07
};

struct sceMcStDateTime
{   // size 0x8
    unsigned char Resv2;                         // 0x00
    unsigned char Sec;                           // 0x01
    unsigned char Min;                           // 0x02
    unsigned char Hour;                          // 0x03
    unsigned char Day;                           // 0x04
    unsigned char Month;                         // 0x05
    unsigned short Year;                         // 0x06
};

struct sceMcTblGetDir
{   // size 0x40
    sceMcStDateTime _Create;                     // 0x00
    sceMcStDateTime _Modify;                     // 0x08
    unsigned int FileSizeByte;                   // 0x10
    unsigned short AttrFile;                     // 0x14
    unsigned short Reserve1;                     // 0x16
    unsigned int Reserve2;                       // 0x18
    unsigned int PdaAplNo;                       // 0x1c
    unsigned char EntryName[32];                 // 0x20
};

struct sceMcIconSys
{   // size 0x3c4
    unsigned char Head[4];                       // 0x00
    unsigned short Reserv1;                      // 0x04
    unsigned short OffsLF;                       // 0x06
    unsigned int Reserv2;                        // 0x08
    unsigned int TransRate;                      // 0x0c
    int BgColor[4][4];                           // 0x10
    float LightDir[3][4];                        // 0x50
    float LightColor[3][4];                      // 0x80
    float Ambient[4];                            // 0xb0
    unsigned char TitleName[68];                 // 0xc0
    unsigned char FnameView[64];                 // 0x104
    unsigned char FnameCopy[64];                 // 0x144
    unsigned char FnameDel[64];                  // 0x184
    unsigned char Reserve3[512];                 // 0x1c4
};

struct sceCslBuffGrp
{   // size 0x8
    int buffNum;                                 // 0x00
    sceCslBuffCtx *buffCtx;                      // 0x04
};

struct sceCslBuffCtx
{   // size 0x8
    int sema;                                    // 0x00
    void *buff;                                  // 0x04
};

struct sceMSInHsMsg
{   // size 0x7
    unsigned char d[7];                          // 0x00
};

struct sceCslCtx
{   // size 0x14
    int buffGrpNum;                              // 0x00
    sceCslBuffGrp *buffGrp;                      // 0x04
    void *conf;                                  // 0x08
    void *callBack;                              // 0x0c
    char * *extmod;                              // 0x10
};

struct sceSifDmaData
{   // size 0x10
    unsigned int data;                           // 0x00
    unsigned int addr;                           // 0x04
    unsigned int size;                           // 0x08
    unsigned int mode;                           // 0x0c
};

struct sceHSynChStat
{   // size 0x10
    unsigned char ch[16];                        // 0x00
};

struct sceSdEffectAttr
{   // size 0x14
    int core;                                    // 0x00
    int mode;                                    // 0x04
    short depth_L;                               // 0x08
    short depth_R;                               // 0x0a
    int delay;                                   // 0x0c
    int feedback;                                // 0x10
};

enum sceMpegCbType
{
    MpegCbStr = 1701016326,
    MpegCbTimeStamp = 1701016325,
    MpegCbBackground = 1701016324,
    MpegCbRestartDMA = 1701016323,
    MpegCbStopDMA = 1701016322,
    MpegCbNodata = 1701016321,
    MpegCbError = 1701016320,
};

struct sceMpegCbDataStr
{   // size 0x20
    sceMpegCbType type;                          // 0x00
    unsigned char *header;                       // 0x04
    unsigned char *data;                         // 0x08
    unsigned int len;                            // 0x0c
    long pts;                                    // 0x10
    long dts;                                    // 0x18
};

struct sceMpeg
{   // size 0x48
    int width;                                   // 0x00
    int height;                                  // 0x04
    int frameCount;                              // 0x08
    long pts;                                    // 0x10
    long dts;                                    // 0x18
    unsigned long flags;                         // 0x20
    long pts2nd;                                 // 0x28
    long dts2nd;                                 // 0x30
    unsigned long flags2nd;                      // 0x38
    void *sys;                                   // 0x40
};

struct sceMpegCbDataTimeStamp
{   // size 0x18
    sceMpegCbType type;                          // 0x00
    long pts;                                    // 0x08
    long dts;                                    // 0x10
};

struct sceMpegCbDataError
{   // size 0x8
    sceMpegCbType type;                          // 0x00
    char *errMessage;                            // 0x04
};

union sceMpegCbData
{   // size 0x20
    sceMpegCbType type;                          // 0x00
    sceMpegCbDataError error;                    // 0x00
    sceMpegCbDataTimeStamp ts;                   // 0x00
    sceMpegCbDataStr str;                        // 0x00
};

struct sceIpuRGB32
{   // size 0x400
    unsigned int pix[256];                       // 0x00
};

struct sceGifPacket
{   // size 0x10
    unsigned int *pCurrent;                      // 0x00
    u_long128 *pBase;                            // 0x04
    u_long128 *pDmaTag;                          // 0x08
    unsigned long *pGifTag;                      // 0x0c
};

struct sceIpuDmaEnv
{   // size 0x24
    unsigned int d4madr;                         // 0x00
    unsigned int d4tadr;                         // 0x04
    unsigned int d4qwc;                          // 0x08
    unsigned int d4chcr;                         // 0x0c
    unsigned int d3madr;                         // 0x10
    unsigned int d3qwc;                          // 0x14
    unsigned int d3chcr;                         // 0x18
    unsigned int ipubp;                          // 0x1c
    unsigned int ipuctrl;                        // 0x20
};

#endif // SCE_H

struct ccDrawEnv {
    char pad0[0x30];
    float ambient[3];               /* 0x30 */
    char pad3c[0xa8 - 0x3c];
    unsigned short mipmode : 5;     /* 0xa8 */
    unsigned short mmag : 1;
    unsigned short mmin : 3;
    unsigned short rest_a8 : 7;
    unsigned char lo_aa : 3;        /* 0xaa */
    unsigned char mxl : 2;
    unsigned char hi_aa : 3;
    unsigned char pad_ab;
    unsigned short tbp1 : 12;       /* 0xac */
    unsigned short hi_ac : 4;
    void SetMipmap(int tbp, int mxl);
    void SetMipmapMode(int mag, int min);
    void SetAmbient(float *v);
};

void ccDrawEnv::SetMipmap(int tbp, int max)
{
    mxl = max;
    tbp1 = tbp;
}

void ccDrawEnv::SetMipmapMode(int mag, int min)
{
    mmag = mag;
    mmin = min;
}

void ccDrawEnv::SetAmbient(float *v)
{
    ambient[0] = v[0];
    ambient[1] = v[1];
    ambient[2] = v[2];
}

unsigned int ccAnmCtrlColor_GetSize(unsigned int type)
{
    switch (type)
    {
    case 1:
        return 16;
    case 2:
        return 16;
    }
    return 0;
}

unsigned int ccAnmCtrlFloat_GetSize(unsigned int type)
{
    if (type == 2)
        return 16;
    if (type == 1)
        return 16;
    return 0;
}

struct ccLayer {
    ccLayer *next;
    void Del();
};
static ccLayer *s_layerTop;

void ccLayer::Del()
{
    ccLayer **pp = &s_layerTop;
    ccLayer *p;
    for (p = *pp; p != 0; p = p->next)
    {
        if (p == this)
        {
            *pp = p->next;
            return;
        }
        pp = &p->next;
    }
}
struct ccChunkIndex;
struct ccClump;
struct ccExtRef {
    ccChunkIndex *index;    /* 0x00 */
    char pad04[0x10];
    ccClump *clump;         /* 0x14 */
};
struct ccClump {
    char pad00[0x2c];
    ccExtRef *ext;          /* 0x2c */
};
struct ccChunkIndex {
    char *name;             /* 0x00 */
    char pad04[0x22];
    unsigned short type;    /* 0x26 */
    char pad28[4];
    ccExtRef *ext;          /* 0x2c */
};

const ccChunkIndex *ccGetExternalIndex(const ccChunkIndex *index)
{
    while (index->type == 0xa00)
    {
        ccExtRef *ext = index->ext->clump->ext;
        if (ext == 0 || ext == (ccExtRef *)4)
            return 0;
        index = ext->index;
    }
    return index;
}

const ccChunkIndex *ccGetExternalCCSIndex(const ccChunkIndex *index)
{
    return (index->name[0] == 0x23) ? index->ext->index : index;
}
struct ccEffObj {
    char pad000[0xc0];
    unsigned short frameMax;    /* 0xc0 */
    char pad0c2[0x106 - 0xc2];
    unsigned short frame;       /* 0x106 */
    int Animate(int step);
    int CheckAnimate();
};

int ccEffObj::Animate(int step)
{
    if (frame == 0xffff)
        return -1;
    if (frame == 0xfffe)
        frame = step - 1;
    else
        frame += step;
    if (frame >= frameMax)
        frame = 0xffff;
    return frame;
}

int ccEffObj::CheckAnimate()
{
    return (frame == 0xffff) ? 0 : 1;
}

typedef unsigned Handle;

struct Pic {
    int type;
    unsigned char mode;
    char pad03[5];
    int width;
    int height;
};

static unsigned char near g_1D0A[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x0f, 0x0f, 0x3f, 0x3f, 0x7f, 0x3f, 0x7f };
static unsigned char near g_1D1A[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xf0, 0xf0, 0xfc, 0xfc, 0xfe, 0xfc, 0xfe };
static unsigned char near g_1D2A[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };
static unsigned char near g_1D3A[16] = { 0xfc, 0xfe, 0xfc, 0xfe, 0xfc, 0xfe, 0xfc, 0xfe, 0xfc, 0xfe, 0xfc, 0xfe, 0xfc, 0xfe, 0xfc, 0xfe };
static unsigned char near g_1D4A[16] = { 0x3f, 0x7f, 0x3f, 0x7f, 0x3f, 0x7f, 0x3f, 0x7f, 0x3f, 0x7f, 0x3f, 0x7f, 0x3f, 0x7f, 0x3f, 0x7f };
static unsigned char near g_1D5A[16] = { 0x3f, 0x7f, 0x3f, 0x7f, 0x0f, 0x3f, 0, 0x0f, 0, 0, 0, 0, 0, 0, 0, 0 };
static unsigned char near g_1D6A[16] = { 0xfc, 0xfe, 0xfc, 0xfe, 0xf0, 0xfc, 0, 0xf0, 0, 0, 0, 0, 0, 0, 0, 0 };
static unsigned char near g_1D7A[16] = { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0, 0xff, 0, 0, 0, 0, 0, 0, 0, 0 };
static unsigned char near g_1D8A[16] = { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };
static unsigned char near g_1D9A[16] = { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x3e, 0xff, 0x0e, 0x1f, 0x06, 0x0f, 0x02, 0x07, 0, 0x02 };
static unsigned char near g_1DAA[16] = { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x7c, 0xff, 0x70, 0xf8, 0x60, 0xf0, 0x40, 0xe0, 0, 0x40 };

extern void far * far malloc(unsigned size);
extern void far * far curFontPtr;
extern void far Punt(char far *format, ...);
extern char far * far strcpy(char far *dest, char far *src);
extern int far font_StringWidth(char far *text);
extern int far _font_FontHeight(void far *font);
extern Handle far mem_Alloc(unsigned long size, int flags, char far *name);
extern char far * far mem_Lock(Handle h);
extern void far ClearBuffer(char far *buf, int size);
extern void far CopyChar(unsigned char far *pattern, int x, int y, char far *dest);
extern void far CopyCharRep(unsigned char far *pattern, int dx, int y, char far *dest, int count);
extern char far * far font_MakeImage(char far *s, int x, void far *font);
extern void far MoveTextToBalloon(char far *image, char far *dest, int x, int y);
extern Handle far mem_Unlock(Handle h);
extern void far free(void far * p);
extern char near displayType;
Handle far ConvertMonoMaskToTandy(Handle h);
Handle far ConvertMonoMaskToColor(Handle h);
extern void far exchange(char far *dest, char far *src, int n);

Handle far MakeBalloon(char far *text, int tail)
{
    int bottom;
    int i;
    int widest;
    int height;
    int bytes;
    int cols;
    int rowBytes;
    Handle h;
    char far *p;
    char far *q;

    {
        char far *buf;
        char far *lines[10];
        int n;
        buf = malloc(300);
        if (curFontPtr == 0)
            Punt("BAD font in MakeBaloon");
        strcpy(buf, text);
        lines[0] = buf;
        for (n = i = 0; lines[0][i]; i++) {
            if (n >= 10)
                break;
            if (lines[0][i] == '\\' && lines[0][i + 1] == 'n') {
                lines[0][i] = 0;
                i++;
                lines[++n] = lines[0] + i + 1;
            }
        }
        widest = 0;
        for (i = 0; i <= n; i++)
            if (font_StringWidth(lines[i]) > widest)
                widest = font_StringWidth(lines[i]);
        height = _font_FontHeight(curFontPtr) * (n + 1) + 16;
        widest += 16;
        widest = (widest + 7) & ~7;
        bytes = (height + 1) * widest / 4;
        h = mem_Alloc((unsigned)(bytes + 12), 1, "balloon");
        p = mem_Lock(h);
        ClearBuffer(p + 8, bytes);
        ((struct Pic far *)p)->width = widest;
        ((struct Pic far *)p)->height = height;
        bottom = height - 8;
        cols = (widest >> 3) - 2;
        CopyChar(g_1D0A, 0, 0, p + 8);
        CopyCharRep(g_1D2A, 1, 0, p + 8, cols);
        CopyChar(g_1D1A, cols + 1, 0, p + 8);
        for (i = 8; i < bottom; i += 8) {
            CopyCharRep(g_1D8A, 1, i, p + 8, cols);
            CopyChar(g_1D4A, 0, i, p + 8);
            CopyChar(g_1D3A, cols + 1, i, p + 8);
        }
        for (i = 0; i <= n; i++)
            MoveTextToBalloon(font_MakeImage(lines[i], (unsigned)(-font_StringWidth(lines[i]) & 6) >> 1,
                                       curFontPtr), p + 8, 1, _font_FontHeight(curFontPtr) * i + 6);
        bottom = _font_FontHeight(curFontPtr) * i + 6;
        CopyChar(g_1D6A, cols + 1, bottom, p + 8);
        CopyChar(g_1D5A, 0, bottom, p + 8);
        CopyCharRep(g_1D7A, 1, bottom, p + 8, cols);
        if (tail)
            CopyChar(g_1D9A, cols - 1, bottom, p + 8);
        else
            CopyChar(g_1DAA, 1, bottom, p + 8);
        (((struct Pic far *)p)->height)--;
        if (n < 1)
            (((struct Pic far *)p)->height)--;
        free(buf);
    }
    rowBytes = ((struct Pic far *)p)->width / 8;
    if (displayType == 2 || displayType == 10) {
        mem_Unlock(h);
        return ConvertMonoMaskToTandy(h);
    }
    if (!(displayType & 1)) {
        mem_Unlock(h);
        return ConvertMonoMaskToColor(h);
    }
    q = p + 12;
    for (i = 0; i < height; i++) {
        exchange(q, q + rowBytes, rowBytes);
        q += rowBytes;
        q += rowBytes;
    }
    *(int far *)p = 3;
    p[2] = 1;
    mem_Unlock(h);
    return h;
}

extern void far MaskMono2Tandy(char far *src, char far *dst);
extern void far mem_Free(Handle h);

Handle far ConvertMonoMaskToTandy(Handle h)
{
    struct Pic far *src;
    struct Pic far *dst;
    Handle nh;
    int width;
    int height;

    src = (struct Pic far *)mem_Lock(h);
    width = src->width;
    height = src->height;
    if (displayType == 10)
        nh = mem_Alloc((unsigned)((((width * 4 + 31) / 32) * height + 3) * 4), 1, "tdyballoon");
    else
        nh = mem_Alloc((unsigned)(height * width / 2 + 12), 1, "tdyballoon");
    dst = (struct Pic far *)mem_Lock(nh);
    dst->width = width;
    dst->height = height;
    dst->type = 3;
    if (displayType == 10)
        dst->mode = 0x84;
    else
        dst->mode = 4;
    MaskMono2Tandy((char far *)src + 8, (char far *)dst + 8);
    mem_Unlock(h);
    mem_Unlock(nh);
    mem_Free(h);
    return nh;
}

extern int far WinPrintf(char far *, ...);
extern void far * far memcpy(void far *, void far *, unsigned);
extern void far invert(char far *, int);

Handle far ConvertMonoMaskToColor(Handle h)
{
    struct Pic far *src;
    struct Pic far *dst;
    Handle nh;
    int width;
    int height;
    int row;
    int rb;
    char far *s;
    char far *d;

    src = (struct Pic far *)mem_Lock(h);
    width = src->width;
    height = src->height;
    nh = mem_Alloc((unsigned)(width / 8 * height * 5 + 12), 1, "clrbln");
    dst = (struct Pic far *)mem_Lock(nh);
    dst->width = width;
    dst->height = height;
    dst->mode = 4;
    dst->type = 3;
    s = (char far *)src + 12;
    d = (char far *)dst + 12;
    rb = width / 8;
    WinPrintf("\nBalloon Size=%d, %d", width, height);
    for (row = 0; row < height; row++) {
        memcpy(d, s + rb, rb);
        d += rb;
        if (displayType != 10)
            invert(s, rb);
        memcpy(d, s, rb);
        d += rb;
        memcpy(d, s, rb);
        d += rb;
        memcpy(d, s, rb);
        d += rb;
        memcpy(d, s, rb);
        d += rb;
        s += rb;
        s += rb;
    }
    mem_Unlock(h);
    mem_Unlock(nh);
    mem_Free(h);
    return nh;
}

void WindowsMemCpy(char huge *d, char huge *s, unsigned long n)
{
    unsigned long i;
    for (i = 0; i < n; i++)
        *d++ = *s++;
}

typedef struct {
    short tmHeight, tmAscent, tmDescent, tmInternalLeading, tmExternalLeading;
    short tmAveCharWidth, tmMaxCharWidth, tmWeight, tmOverhang;
    short tmDigitizedAspectX, tmDigitizedAspectY;
    unsigned char tmFirstChar, tmLastChar, tmDefaultChar, tmBreakChar;
    unsigned char tmItalic, tmUnderlined, tmStruckOut, tmPitchAndFamily, tmCharSet;
}
TEXTMETRIC;
extern int near smallFontH;
extern int near rootWnd;
extern int near clipDC;
extern unsigned char near fontWidth;
extern unsigned char near fontHeight;
static int near clipPalette;
static int near savedFont;
static unsigned char near smallAvgWidthByte;
static unsigned char near bigAvgWidthByte;
static unsigned char far smallFontHeightByte;
extern int far pascal AddFontResource(char far *filename);
extern long far pascal SendMessage(int hwnd, unsigned int msg, unsigned int wParam, long lParam);
extern int far pascal CreateFont(int height, int width, int escapement, int orientation,
                                  int weight, unsigned char italic, unsigned char underline,
                                  unsigned char strikeOut, unsigned char charSet,
                                  unsigned char outPrecision, unsigned char clipPrecision,
                                  unsigned char quality, unsigned char pitchAndFamily,
                                  char far *faceName);
extern int far pascal GetDC(int hwnd);
extern int far pascal ReleaseDC(int hwnd, int hdc);
extern int far pascal SelectObject(int hdc, int obj);
extern int far pascal GetTextMetrics(int hdc, TEXTMETRIC far *tm);
extern long far pascal SetMapperFlags(int hdc, long flags);
extern int near bigFontH;
static unsigned char far bigFontHeightByte;

void far GSetSmallFont(void)
{
    TEXTMETRIC tm;
    int hdc;
    int oldFont;

    if (smallFontH == 0) {
        if (AddFontResource("fontres.fon"))
            SendMessage(-1, 0x1d, 0, 0L);
        smallFontH = CreateFont(8, 8, 0, 0, 0x190, 0, 0, 0, 0, 2, 1, 2, 1, "Gaia8x8");
        hdc = GetDC(rootWnd);
        oldFont = SelectObject(hdc, smallFontH);
        savedFont = oldFont;
        GetTextMetrics(hdc, &tm);
        smallAvgWidthByte = (unsigned char)(tm.tmExternalLeading + tm.tmHeight);
        smallFontHeightByte = (unsigned char)((tm.tmAveCharWidth + tm.tmMaxCharWidth) / 2);
        SetMapperFlags(hdc, 0L);
        SelectObject(hdc, savedFont);
        ReleaseDC(rootWnd, hdc);
        savedFont = 0;
    }
    if (clipDC != 0) {
        SetMapperFlags(clipDC, 0L);
        if (savedFont == 0)
            savedFont = SelectObject(clipDC, smallFontH);
        else
            SelectObject(clipDC, smallFontH);
    }
    fontWidth = smallFontHeightByte;
    fontHeight = smallAvgWidthByte;
}

void far GSetBigFont(void)
{
    TEXTMETRIC tm;
    int hdc;
    int oldFont;

    if (bigFontH == 0) {
        if (AddFontResource("fontres.fon"))
            SendMessage(-1, 0x1d, 0, 0L);
        bigFontH = CreateFont(0xe, 8, 0, 0, 0x190, 0, 0, 0, 0, 2, 1, 2, 1, "Gaia8x14");
        hdc = GetDC(rootWnd);
        oldFont = SelectObject(hdc, bigFontH);
        savedFont = oldFont;
        GetTextMetrics(hdc, &tm);
        bigAvgWidthByte = (unsigned char)(tm.tmExternalLeading + tm.tmHeight);
        bigFontHeightByte = (unsigned char)((tm.tmAveCharWidth + tm.tmMaxCharWidth) / 2);
        SetMapperFlags(hdc, 0L);
        SelectObject(hdc, savedFont);
        ReleaseDC(rootWnd, hdc);
        savedFont = 0;
    }
    if (clipDC != 0) {
        SetMapperFlags(clipDC, 0L);
        if (savedFont == 0)
            savedFont = SelectObject(clipDC, bigFontH);
        else
            SelectObject(clipDC, bigFontH);
    }
    fontWidth = bigFontHeightByte;
    fontHeight = bigAvgWidthByte;
}

extern int far pascal DeleteObject(int handle);
extern int far pascal RemoveFontResource(char far *filename);

void GCloseFonts(void)
{
    if (bigFontH)
        DeleteObject(bigFontH);
    if (smallFontH)
        DeleteObject(smallFontH);
    RemoveFontResource("fontres.fon");
}

extern unsigned int far strlen(char far *text);
extern unsigned char near displayType;
extern unsigned char near monoPat;
extern int near _backColor;
extern int near _foreColor;
struct StrPos { int x; int y; };
extern struct StrPos far lastStrPos;
extern long far pascal SetBkColor(int dc, unsigned long color);
extern int far pascal SetTextColor(int dc, unsigned long color);
extern int far pascal SetBkMode(int dc, int mode);
extern int far pascal SetMapMode(int dc, int mode);
extern int far pascal SetTextAlign(int dc, int mode);
extern int far pascal TextOut(int dc, int x, int y, char far *text, int count);
extern unsigned long far pascal GetTextExtent(int dc, char far *text, int count);

void far GPutStr(int x, int y, char far *text)
{
    unsigned long extent;
    if (!(displayType & 1)) {
        SetBkColor(clipDC, 0x01000000UL | (unsigned long)(_backColor & 0x0f));
        SetTextColor(clipDC, 0x01000000UL | (unsigned long)(_foreColor & 0x0f));
    } else if (monoPat & 0x80) {
        SetBkColor(clipDC, 0x00ffffffUL);
        SetTextColor(clipDC, 0);
    } else {
        SetBkColor(clipDC, 0);
        SetTextColor(clipDC, 0x00ffffffUL);
    }
    SetBkMode(clipDC, 2);
    SetMapMode(clipDC, 1);
    SetTextAlign(clipDC, 0);
    TextOut(clipDC, x, y, text, strlen(text));
    lastStrPos.y = y;
    extent = GetTextExtent(clipDC, text, strlen(text));
    lastStrPos.x = x + (int)extent;
}

extern int far pascal MessageBox(int window, char far *text,
                                  char far *caption, unsigned style);

void PopMsg(char far *text)
{
    MessageBox(rootWnd, text, "Message", 0x40);
}

void Error(char far *text)
{
    MessageBox(rootWnd, text, "Error Message", 0x10);
}

extern unsigned long far pascal GetTickCount(void);

unsigned long TickCount(void)
{
    return GetTickCount() / 55L;
}

extern int far pascal KillTimer(int window, unsigned int timer);
extern int far pascal Wvsprintf(char far *buffer, char far *format,
                                char far *arguments);
extern void far exit(int status);

void Punt(char far *format, ...)
{
    char buffer[0x200];

    KillTimer(rootWnd, 0);
    Wvsprintf(buffer, format, (char far *)(&format + 1));
    MessageBox(rootWnd, buffer, "Fatal Error", 0x10);
    exit(1);
}

extern unsigned far pascal CreateSolidBrush(unsigned long);
unsigned CreateMonoSolidBrush(int c)
{
    switch (c & 0x70) {
    case 0: return CreateSolidBrush(0L);
    case 0x10: return CreateSolidBrush(0x606060L);
    case 0x20: return CreateSolidBrush(0x808080L);
    case 0x30: return CreateSolidBrush(0xa0a0a0L);
    case 0x50: return CreateSolidBrush(0xc0c0c0L);
    case 0x60: return CreateSolidBrush(0x202020L);
    default: return CreateSolidBrush(0xffffffL);
    }
}

struct InvertRect { int left; int top; int right; int bottom; };
extern void far pascal InvertRect(int dc, struct InvertRect far *rect);
void GInvBox(int x1, int y1, int x2, int y2)
{
    struct InvertRect rect;
    rect.left = (x2 > x1) ? x1 : x2;
    rect.top = (y2 > y1) ? y1 : y2;
    rect.right = ((x2 < x1) ? x1 : x2) + 1;
    rect.bottom = ((y2 < y1) ? y1 : y2) + 1;
    InvertRect(clipDC, &rect);
}

void GSetAttrib(int foreColor, int backColor, int pattern)
{
    if (displayType & 1) {
        if (foreColor == backColor) {
            _foreColor = pattern;
            _backColor = pattern;
            goto finish;
        }
    }

    _backColor = backColor;
    _foreColor = foreColor;

finish:
    monoPat = (unsigned char)pattern;
}

struct WinRect { int left; int top; int right; int bottom; };
extern int far pascal FillRect(int dc, struct WinRect far *rect, int brush);

void far GBoxFill(int x1, int y1, int x2, int y2, signed char color)
{
    struct WinRect rect;
    int brush;

    rect.left = x1 < x2 ? x1 : x2;
    rect.top = y1 < y2 ? y1 : y2;
    rect.right = (x1 > x2 ? x1 : x2) + 1;
    rect.bottom = (y1 > y2 ? y1 : y2) + 1;

    if (!(displayType & 1)) {
        brush = CreateSolidBrush(0x01000000L | (unsigned long)(color & 0x0f));
    } else {
        brush = CreateMonoSolidBrush(color);
    }
    FillRect(clipDC, &rect, brush);
    DeleteObject(brush);
}

void far GPatBox(int x1, int y1, int x2, int y2, register int pattern)
{
    struct WinRect rect;
    int brush;
    register int savedPattern;

    savedPattern = pattern;

    rect.left = x2 <= x1 ? x2 : x1;
    rect.top = y2 <= y1 ? y2 : y1;
    rect.right = (x2 >= x1 ? x2 : x1) + 1;
    rect.bottom = (y2 >= y1 ? y2 : y1) + 1;

    if (!(displayType & 1)) {
        brush = CreateSolidBrush(0x01000000L | (unsigned long)(savedPattern & 0x0f));
    } else {
        brush = CreateMonoSolidBrush(savedPattern);
    }
    FillRect(clipDC, &rect, brush);
    DeleteObject(brush);
}

long BitmapImageSize(int w,int h,int planes) { return (((long)w*planes+31)/32)*h*4; }

#define BIT_AT(index,b) ((src[index] >> (b)) & 1)
#define APPEND_BIT(v,index,b) (((v) << 1) | BIT_AT(index,b))
#define PIXEL(b) \
    APPEND_BIT(APPEND_BIT(APPEND_BIT(BIT_AT(offset + plane * 3,b), \
        offset + plane * 2,b), offset + plane,b), offset,b)
#define PIXEL_PAIR(b) \
    APPEND_BIT(APPEND_BIT(APPEND_BIT(APPEND_BIT(PIXEL(b), \
        offset + plane * 3,(b)-1), offset + plane * 2,(b)-1), \
        offset + plane,(b)-1), offset,(b)-1)

void far ConvertMaskBitmap(unsigned char huge *dst, unsigned char huge *mask, unsigned char huge *src, int height, int width)
{
    unsigned long pitch, plane;
    int row, col;
    unsigned long base, offset;
    int bit;

    pitch = ((width * 4 + 31) / 32) * 4;
    if (width % 8 == 0)
        plane = width / 8;
    else
        plane = width / 8 + 1L;
    for (row = 0; row < height; ++row) {
        base = (height - row - 1) * plane * 5;
        for (col = 0; col < plane; ++col)
            mask[(height - row - 1) * plane + col] = src[base + col];
        for (col = 0; col < pitch; ++col) {
            offset = base + col / 4 + plane;
            bit = 7 - (col % 4) * 2;
            dst[row * pitch + col] = PIXEL_PAIR(bit);
        }
    }
}

#define EXT int
#define OVER(pos, ext, lim) ((pos) + (ext) > (lim))
#define CLIP(out, pos, ext, lim) if (OVER(pos, ext, lim)) { *out = lim - pos; } else *out = ext;

void far CalcBitmapStuff(EXT limitHeight, EXT limitWidth, EXT height, EXT width,
                         int x, int y, int far *xOffset, EXT far *outWidth,
                         int far *yOffset, EXT far *outHeight)
{
    if (x < 0) {
        *xOffset = -x;
        *outWidth = width;
    } else {
        *xOffset = 0;
        CLIP(outWidth, x, width, limitWidth)
    }
    if (y < 0) {
        *yOffset = -y;
        *outHeight = height;
    } else {
        *yOffset = 0;
        CLIP(outHeight, y, height, limitHeight)
    }
}

void far ConvertMaskBitmap2(unsigned char huge *dst, unsigned char huge *src,
                     int dstHeight, int dstWidth, int height, int width, int x, int y)
{
    unsigned long pitch, plane;
    long row, col;
    unsigned long base, offset;
    int bit;
    int left, right, top, bottom;

    pitch = ((dstWidth * 4 + 31) / 32) * 4;
    if (width % 8 == 0)
        plane = width / 8;
    else
        plane = width / 8 + 1L;
    CalcBitmapStuff(dstHeight, dstWidth, height, width, x, y,
                    &left, &right, &top, &bottom);
    for (row = top; row < bottom; ++row) {
        base = (height - row - 1) * plane * 5;
        for (col = left >> 1; col < right >> 1; ++col) {
            offset = base + col / 4 + plane;
            bit = 7 - (col % 4) * 2;
            switch ((src[base + (col >> 2)] << ((col & 3) * 2)) & 0xc0) {
            case 0x40:
                dst[(row + y) * pitch + (x >> 1) + col] =
                    (dst[(row + y) * pitch + (x >> 1) + col] & 0xf0) | PIXEL(bit - 1);
                break;
            case 0x80:
                dst[(row + y) * pitch + (x >> 1) + col] =
                    (dst[(row + y) * pitch + (x >> 1) + col] & 0x0f) | (PIXEL(bit) << 4);
                break;
            case 0xc0:
                dst[(row + y) * pitch + (x >> 1) + col] = PIXEL_PAIR(bit);
                break;
            }
        }
    }
}

void far ConvertBitmap(unsigned char huge *dst, unsigned char huge *src, int height, int width)
{
    unsigned long pitch, plane;
    long row, col;
    unsigned long base, offset;
    int bit;

    pitch = ((width * 4 + 31) / 32) * 4;
    if (width % 8 == 0)
        plane = width / 8;
    else
        plane = width / 8 + 1L;
    for (row = 0; row < height; ++row) {
        base = (height - row - 1) * plane * 4;
        for (col = 0; col < pitch; ++col) {
            offset = base + col / 4;
            bit = 7 - (col % 4) * 2;
            dst[row * pitch + col] = PIXEL_PAIR(bit);
        }
    }
}

void far ConvertBitmap2(unsigned char huge *dst, unsigned char huge *src,
                     int dstHeight, int dstWidth, int height, int width, int x, int y)
{
    unsigned long pitch, plane;
    long row, col;
    unsigned long base, offset;
    int bit;
    int left, right, top, bottom;

    pitch = ((dstWidth * 4 + 31) / 32) * 4;
    if (width % 8 == 0)
        plane = width / 8;
    else
        plane = width / 8 + 1L;
    CalcBitmapStuff(dstHeight, dstWidth, height, width, x, y,
                    &left, &right, &top, &bottom);
    for (row = top; row < bottom; ++row) {
        base = (height - row - 1) * plane * 4;
        for (col = left >> 1; col < right >> 1; ++col) {
            offset = base + col / 4;
            bit = 7 - (col % 4) * 2;
            dst[(row + y) * pitch + (x >> 1) + col] = PIXEL_PAIR(bit);
        }
    }
}

#undef PIXEL_PAIR
#undef PIXEL
#undef APPEND_BIT
#undef BIT_AT

extern void far *memcpy(void far *, const void far *, unsigned);

void far CopyBitmap2(unsigned char huge *dst, unsigned char huge *src,
                     int dstHeight, int dstWidth, int height, int width, int x, int y)
{
    unsigned long pitch, bytes, stride;
    long row;
    int left, right, top, bottom;
    unsigned char far *d, far *s;
    unsigned count;

    pitch = ((dstWidth * 4 + 31) / 32) * 4;
    stride = ((width * 4 + 31) / 32) * 4;
    if (width % 2 == 0)
        bytes = width / 2;
    else
        bytes = width / 2 + 1L;
    CalcBitmapStuff(dstHeight, dstWidth, height, width, x, y,
                    &left, &right, &top, &bottom);
    for (row = top; row < bottom; ++row) {
        d = &dst[(row+y)*pitch + (left >> 1) + (x >> 1)];
        s = &src[row*stride];
        count = (unsigned)(bytes - (left >> 1));
        memcpy(d, s, count);
    }
}

struct MonoMaskPair { unsigned char left; unsigned char right; };
struct MonoMaskTables { struct MonoMaskPair pair[8]; int word[8]; };
static struct MonoMaskTables near monoMasks = {
    {{0x00,0x00},{0x80,0x7f},{0xc0,0x3f},{0xe0,0x1f},
     {0xf0,0x0f},{0xf8,0x07},{0xfc,0x03},{0xfe,0x01}},
    {-256,-128,-64,-32,-16,-8,-4,-2}
};

#define MONO_SRC ((height-row-1)*stride + col)
#define MONO_DST ((row+y)*pitch + (x >> 3) + col)

void far CopyMonoBitmap(unsigned char huge *dst, unsigned char huge *src,
                     int dstHeight, int dstWidth, int height, int width, int x, int y)
{
    int pitch, stride, rows, row, col, shift;
    unsigned char diff;

    pitch = ((dstWidth + 31) / 32) * 4;
    stride = (width + 7) / 8;
    rows = height < dstHeight ? height : dstHeight;
    shift = x & 7;
    if (shift) {
        for (row = 0; row < rows; ++row) {
            for (col = 0; col < stride - 1; ++col) {
                unsigned window = ((src[MONO_SRC] << 8) | (unsigned)src[MONO_SRC + 1]) >> shift;
                diff = (window >> 8) ^ dst[MONO_DST];
                diff &= monoMasks.pair[shift].right;
                dst[MONO_DST] ^= diff;
                diff = window ^ dst[MONO_DST + 1];
                if (col + 1 == stride && (width & 7))
                    diff &= monoMasks.pair[shift].left & (monoMasks.word[width & 7] >> shift);
                else
                    diff &= monoMasks.pair[shift].left;
                dst[MONO_DST + 1] ^= diff;
            }
            {
                unsigned window = src[MONO_SRC] << (8 - shift);
                if (stride < 2) {
                    diff = ((window >> 8) ^ dst[MONO_DST]) & monoMasks.pair[shift].right;
                    dst[MONO_DST] ^= diff;
                }
                diff = window ^ dst[MONO_DST + 1];
                if (width & 7)
                    diff &= (monoMasks.word[width & 7] << (8 - shift)) & monoMasks.pair[shift].left;
                else
                    diff &= monoMasks.pair[shift].left;
                dst[MONO_DST + 1] ^= diff;
            }
        }
    } else {
        int count = pitch - (x >> 3) < stride ? pitch - (x >> 3) : stride;
        for (row = 0; row < rows; ++row) {
            unsigned char far *d, far *s;
            d = &dst[(row+y)*pitch + (x >> 3)];
            s = &src[(height-row-1)*stride];
            memcpy(d, s, count);
        }
    }
}

#undef MONO_SRC
#undef MONO_DST

#define MASK_SRC ((long)(height-row-1)*(stride*2) + col)
#define MASK_DST ((long)(row+y)*pitch + (x >> 3) + col)

void far CopyMonoMaskBitmap(unsigned char huge *dst, unsigned char huge *src,
                     int dstHeight, int dstWidth, int height, int width, int x, int y)
{
    int pitch, stride, row, col, shift;
    int left, right, top, bottom, tail;
    unsigned bits;
    char diff;

    pitch = ((dstWidth + 31) / 32) * 4;
    stride = (width + 7) / 8;
    shift = x & 7;
    tail = 1;
    if (x < 0) {
        left = -x;
        right = width;
        shift = 0;
    } else {
        left = 0;
        if (x + width > dstWidth) {
            right = dstWidth - x;
            tail = 0;
        } else right = width;
    }
    if (y < 0) {
        top = -y;
        bottom = height;
    } else {
        top = 0;
        if (y + height > dstHeight)
            bottom = dstHeight - y;
        else bottom = height;
    }

    if (shift) {
        for (row = top; row < bottom; ++row) {
            for (col = left >> 3; col < ((right + 7) >> 3) - 1; ++col) {
                unsigned mask;
                bits = ((src[MASK_SRC + stride] << 8) | (unsigned)src[MASK_SRC + stride + 1]) >> shift;
                diff = (bits >> 8) ^ dst[MASK_DST];
                mask = ((src[MASK_SRC] << 8) | (unsigned)src[MASK_SRC + 1]) >> shift;
                diff &= mask >> 8;
                dst[MASK_DST] ^= diff;
                diff = (bits ^ dst[MASK_DST + 1]) & mask;
                dst[MASK_DST + 1] ^= diff;
            }
            if (tail) {
                unsigned mask, bits;
                mask = src[MASK_SRC] << (8 - shift);
                bits = src[MASK_SRC + stride] << (8 - shift);
                if (stride < 2)
                    dst[MASK_DST] ^= ((bits >> 8) ^ dst[MASK_DST]) & (mask >> 8);
                dst[MASK_DST + 1] ^= (bits ^ dst[MASK_DST + 1]) & mask;
            }
        }
    } else {
        for (row = top; row < bottom; ++row) {
            for (col = left >> 3; col < ((right + 7) >> 3); ++col) {
                diff = src[((height-row)*2-1)*stride + col] ^ dst[(row+y)*pitch + (x >> 3) + col];
                diff &= src[(height-row-1)*stride*2 + col];
                dst[(row+y)*pitch + (x >> 3) + col] ^= diff;
            }
        }
    }
}

#undef MASK_SRC
#undef MASK_DST

struct BitmapInfo {
    unsigned long size;
    long width;
    long height;
    unsigned int planes;
    unsigned int bitCount;
    unsigned long compression;
    unsigned long imageSize;
    long xPixelsPerMeter;
    long yPixelsPerMeter;
    unsigned long colorsUsed;
    unsigned long colorsImportant;
    unsigned char palette[64];
};

extern unsigned int far mem_Alloc(unsigned long bytes, int kind,
                                  char far *name);
extern void far *mem_Lock(unsigned int handle);
extern int far mem_Unlock(unsigned int handle);
extern void far mem_Free(int handle);
extern int near egaPaletteFlag;
extern unsigned char far egargb[];
extern unsigned char far rgb[];
extern int far pascal SetDIBitsToDevice(int dc, int xDest, int yDest,
                                        unsigned int width,
                                        unsigned int height,
                                        int xSource, int ySource,
                                        unsigned int firstScan,
                                        unsigned int scanCount,
                                        void far *bits, void far *info,
                                        unsigned int colorUse);

struct MonoInfo {
    unsigned long size;
    long width;
    long height;
    unsigned int planes;
    unsigned int bitCount;
    unsigned long compression;
    unsigned long imageSize;
    long xPixelsPerMeter;
    long yPixelsPerMeter;
    unsigned long colorsUsed;
    unsigned long colorsImportant;
    unsigned char palette[8];
};

void far DoBitmap(int xDest, int yDest, int width, int height,
                  unsigned char huge *bits, int convert)
{
    unsigned int pixelsHandle;
    unsigned int infoHandle;
    unsigned char huge *pixels;
    struct BitmapInfo far *info;
    int i;

    pixelsHandle = mem_Alloc(BitmapImageSize(width, height, 4) + 32L, 0, "bm");
    infoHandle = mem_Alloc(0x68L, 0, "bm");

    if (bits == 0 || pixelsHandle == 0 || infoHandle == 0)
        goto cleanup;

    pixels = (unsigned char far *)mem_Lock(pixelsHandle);
    info = (struct BitmapInfo far *)mem_Lock(infoHandle);
    SetBkMode(clipDC, 1);

    if (convert) {
        ConvertBitmap(pixels, bits, height, width);
    } else {
        WindowsMemCpy(pixels, bits, BitmapImageSize(width, height, 4));
    }

    info->size = 0x28L;
    info->width = width;
    info->height = height;
    info->planes = 1;
    info->bitCount = 4;
    info->compression = 0L;
    info->imageSize = BitmapImageSize(width, height, 4);
    info->xPixelsPerMeter = 0L;
    info->yPixelsPerMeter = 0L;
    info->colorsUsed = 0L;
    info->colorsImportant = 0L;

    for (i = 0; i < 16; ++i) {
        if (egaPaletteFlag) {
            info->palette[i*4] = egargb[i*4+2];
            info->palette[i*4+1] = egargb[i*4+1];
            info->palette[i*4+2] = egargb[i*4];
        } else {
            info->palette[i*4] = rgb[i*4+2];
            info->palette[i*4+1] = rgb[i*4+1];
            info->palette[i*4+2] = rgb[i*4];
        }
        info->palette[i*4+3] = 0;
    }
    SetDIBitsToDevice(clipDC, xDest, yDest, width, height,
                      0, 0, 0, height,
                      pixels, info, 0);
    mem_Unlock(pixelsHandle);
    mem_Free(pixelsHandle);
    mem_Unlock(infoHandle);
    mem_Free(infoHandle);
    return;

cleanup:
    if (infoHandle != 0)
        mem_Free(infoHandle);
    if (pixelsHandle != 0)
        mem_Free(pixelsHandle);
}

void far ConvertMonoBitmap(unsigned char far *dst, unsigned char far *src,
                           int height, int width)
{

    int rows;
    int srcStride;
    int dstStride;

    dstStride = ((width + 31) / 32) * 4;
    srcStride = (width + 7) / 8;
    for (rows = 0; rows < height; rows++) {
        memcpy(dst + (height-rows-1)*dstStride, src + rows*srcStride, srcStride);
    }
}

void far DoMonoBitmap(int xDest, int yDest, int width, int height,
                  void far *bits, int convert)
{
    unsigned int pixelsHandle;
    unsigned int infoHandle;
    unsigned char huge *pixels;
    struct MonoInfo far *info;

    pixelsHandle = mem_Alloc(BitmapImageSize(width, height, 1) + 32L, 0, "bm");
    infoHandle = mem_Alloc(0x30L, 0, "bm");

    if (bits == 0 || pixelsHandle == 0 || infoHandle == 0)
        goto cleanup;

    pixels = (unsigned char far *)mem_Lock(pixelsHandle);
    info = (struct MonoInfo far *)mem_Lock(infoHandle);
    SetBkMode(clipDC, 1);

    if (convert) {
        ConvertMonoBitmap(pixels, bits, height, width);
    } else {
        WindowsMemCpy(pixels, bits, BitmapImageSize(width, height, 1));
    }

    info->size = 0x28L;
    info->width = width;
    info->height = height;
    info->planes = 1;
    info->bitCount = 1;
    info->compression = 0L;
    info->imageSize = BitmapImageSize(width, height, 1);
    info->xPixelsPerMeter = 0L;
    info->yPixelsPerMeter = 0L;
    info->colorsUsed = 0L;
    info->colorsImportant = 0L;

    if (!(displayType & 1)) {
        int color;

        color = _backColor & 0x0f;
        info->palette[0] = rgb[(color << 2) + 2];
        info->palette[1] = rgb[(color << 2) + 1];
        info->palette[2] = rgb[color << 2];
        info->palette[3] = 0;
        color = _foreColor & 0x0f;
        info->palette[4] = rgb[(color << 2) + 2];
        info->palette[5] = rgb[(color << 2) + 1];
        info->palette[6] = rgb[color << 2];
        info->palette[7] = 0;
    } else if (monoPat & 0x80) {
        info->palette[0] = 0xff;
        info->palette[1] = 0xff;
        info->palette[2] = 0xff;
        info->palette[4] = 0;
        info->palette[5] = 0;
        info->palette[6] = 0;
        info->palette[7] = 0;
        info->palette[3] = 0;
    } else {
        info->palette[4] = 0xff;
        info->palette[5] = 0xff;
        info->palette[6] = 0xff;
        info->palette[0] = 0;
        info->palette[1] = 0;
        info->palette[2] = 0;
        info->palette[3] = 0;
        info->palette[7] = 0;
    }

    SetDIBitsToDevice(clipDC, xDest, yDest, width, height,
                      0, 0, 0, height,
                      pixels, info, 0);
    mem_Unlock(pixelsHandle);
    mem_Free(pixelsHandle);
    mem_Unlock(infoHandle);
    mem_Free(infoHandle);
    return;

cleanup:
    if (infoHandle != 0)
        mem_Free(infoHandle);
    if (pixelsHandle != 0)
        mem_Free(pixelsHandle);
}

void far DoFastBitmap(int xDest, int yDest, int width, int height,
                      void far *bits, int fourByteMode)
{
    unsigned int handle;
    struct BitmapInfo far *info;
    int i;
    handle = mem_Alloc(0x68L, 0, "bm");
    if (bits != 0 && handle != 0) {
        info = (struct BitmapInfo far *)mem_Lock(handle);
        SetBkMode(clipDC, 1);

        info->size = 0x28L;
        info->width = (long)width;
        info->height = (long)height;
        info->planes = 1;
        info->bitCount = 4;
        info->compression = 0L;
        info->imageSize = BitmapImageSize(width, height, 4);
        info->xPixelsPerMeter = 0L;
        info->yPixelsPerMeter = 0L;
        info->colorsUsed = 0L;
        info->colorsImportant = 0L;
        for (i = 0; i < 16; ++i) {
            if (fourByteMode) {
                info->palette[i*4] = egargb[i*4+2];
                info->palette[i*4+1] = egargb[i*4+1];
                info->palette[i*4+2] = egargb[i*4];
            } else {
                info->palette[i*4] = rgb[i*4+2];
                info->palette[i*4+1] = rgb[i*4+1];
                info->palette[i*4+2] = rgb[i*4];
            }
            info->palette[i*4+3] = 0;
        }
        SetDIBitsToDevice(clipDC, xDest, yDest, width, height,
                          0, 0, 0, height, bits, info, 0);
        mem_Unlock(handle);
        goto free_handle;
    }
    if (handle == 0) return;
free_handle:
    mem_Free(handle);
}

void far DoFastMonoBitmap(int xDest, int yDest, int width,
                          int height, void far *bits)
{
    unsigned int handle;
    struct MonoInfo far *info;

    handle = mem_Alloc(0x30L, 0, "bm");
    if (bits != 0 && handle != 0) {
        info = (struct MonoInfo far *)mem_Lock(handle);
        SetBkMode(clipDC, 1);
        info->size = 0x28L;
        info->width = (long)width;
        info->height = (long)height;
        info->planes = 1;
        info->bitCount = 1;
        info->compression = 0L;
        info->imageSize = (((long)width + 31L) / 32L) * (long)height * 4L;
        info->xPixelsPerMeter = 0L;
        info->yPixelsPerMeter = 0L;
        info->colorsUsed = 0L;
        info->colorsImportant = 0L;
        info->palette[0] = 0;
        info->palette[1] = 0;
        info->palette[2] = 0;
        info->palette[3] = 0;
        info->palette[4] = 0xff;
        info->palette[5] = 0xff;
        info->palette[6] = 0xff;
        info->palette[7] = 0;
        SetDIBitsToDevice(clipDC, xDest, yDest, width, height,
                          0, 0, 0, height,
                          bits,
                          info, 0);
        mem_Unlock(handle);
        goto free_handle;
    }
    if (handle == 0) return;
free_handle:
    mem_Free(handle);
}

void far GPutPic(int x, int y, unsigned char far *picture, int mask)
{
    struct Local {
        int x;
        int y;
    } local;

    local.x = x;
    local.y = y;
    if (!(displayType & 1))
        DoBitmap(local.x, local.y, *(int far *)picture,
                 *(int far *)(picture + 2), (void far *)(picture + 4),
                 mask);
    else
        DoMonoBitmap(local.x, local.y, *(int far *)picture,
                     *(int far *)(picture + 2),
                     (void far *)(picture + 4), mask);
}

void GPutImg(int x, int y, unsigned char far *image, int mask)
{
    struct Local { int x,y; } local, far *p = &local;
    int far *words = (int far *)image;

    local.x = x;
    local.y = y;
    DoMonoBitmap(p->x, p->y, words[0], words[1],
                 (void far *)(image + 4), mask);
}

void far GPutPicS(int first, int second, void far *data,
                  int fifth, int sixth, int seventh)
{
    struct Local {
        int x;
        int y;
    } local;

    local.x = first;
    local.y = second;
    if (!(displayType & 1))
        DoBitmap(local.x, local.y, fifth, sixth,
                 data, seventh);
    else
        DoMonoBitmap(local.x, local.y, fifth, sixth,
                     data, seventh);
}

void GPutImgS(int first, int second, void far *data, int fifth, int sixth, int seventh)
{
    struct Local { int x; int y; } local, far *p = &local;
    local.x = first;
    local.y = second;
    DoMonoBitmap(p->x, p->y, fifth, sixth, data, seventh);
}

int GPicSize(int a,int b,int c,int d) { return (((c-a+8)/8)*(d-b+1)+1)*4; }

int GImgSize(int a,int b,int c,int d) { return ((c-a+8)/8)*(d-b+1)+4; }

extern int near updateRgn;
extern int near clipWind;
extern int near paletteH;

extern void far RallocFindMem(long bytes);
extern void InitPalette(void);
extern int far pascal SelectPalette(int dc, int palette, int forceBackground);
extern int far pascal RealizePalette(int dc);

void far MSClipStart(int window)
{
    RallocFindMem(0x4e20L);
    updateRgn = 0;
    clipWind = window;
    clipDC = GetDC(clipWind);
    InitPalette();
    clipPalette = SelectPalette(clipDC, paletteH, 0);
    RealizePalette(clipDC);
    savedFont = 0;
    GSetBigFont();
}

void MSClipEnd(void)
{
    if (clipPalette != 0)
        SelectPalette(clipDC, clipPalette, 0);

    if (savedFont != 0) {
        SelectObject(clipDC, savedFont);
        savedFont = 0;
    }

    ReleaseDC(clipWind, clipDC);
    clipWind = 0;
    clipDC = 0;
}

typedef void (far *PaintCallback)(void);

extern int near mainRootWnd;

extern int far pascal IsWindowVisible(int window);
extern unsigned int far pascal GetProp(int window, char far *name);
extern int far pascal CreateRectRgn(int left, int top, int right, int bottom);
extern int far pascal GetUpdateRgn(int window, int region, int erase);
extern int far pascal BeginPaint(int window, void far *paint);
extern int far pascal EndPaint(int window, void far *paint);
extern long far pascal DefWindowProc(int window, int message,
                                     unsigned int wParam, unsigned long lParam);
extern void far win_DrawWindow(int objectNumber);

long far PaintStuff(int window, int message, unsigned int wParam,
                    unsigned long lParam, PaintCallback callback)
{
    char paint[32];
    int oldPalette;
    int objectNumber;

    if (window == mainRootWnd || window == rootWnd ||
        !IsWindowVisible(window))
        return DefWindowProc(window, message, wParam, lParam);

    objectNumber = GetProp(window, "INDEX");
    RallocFindMem(0x4e20L);
    clipWind = window;
    updateRgn = CreateRectRgn(0, 0, 10, 10);
    GetUpdateRgn(clipWind, updateRgn, 0);
    clipDC = BeginPaint(clipWind, paint);
    if (clipDC == 0)
        goto cleanup;

    InitPalette();
    oldPalette = SelectPalette(clipDC, paletteH, 0);
    RealizePalette(clipDC);
    savedFont = 0;
    GSetBigFont();
    win_DrawWindow(objectNumber);
    if (callback)
        callback();

    if (oldPalette != 0)
        SelectPalette(clipDC, oldPalette, 0);
    if (savedFont != 0) {
        SelectObject(clipDC, savedFont);
        savedFont = 0;
    }
    EndPaint(clipWind, paint);

cleanup:
    DeleteObject(updateRgn);
    {
        register int zero;
        zero = 0;
        updateRgn = zero;
        clipWind = zero;
        clipDC = zero;
        return zero;
    }
}

extern int far pascal CreatePen(int style, int width, unsigned long color);
extern unsigned long far pascal MoveTo(int dc, int x, int y);
extern int far pascal LineTo(int dc, int x, int y);

void far GLine(int x1, int y1, int x2, int y2, int color)
{
    int pen;
    int old;

    if (!(displayType & 1))
        pen = CreatePen(0, 1, (long)(color & 0xf) | 0x01000000L);
    else if (color & 0x40)
        pen = CreatePen(0, 1, 0x00ffffffL);
    else
        pen = CreatePen(0, 1, 0L);
    old = SelectObject(clipDC, pen);
    MoveTo(clipDC, x1, y1);
    LineTo(clipDC, x2, y2);
    SelectObject(clipDC, old);
    DeleteObject(pen);
}

extern void far pascal InvalidateRect(int window, void far *rect,
                                      unsigned flags);
extern void far pascal UpdateWindow(int window);

void RedrawScreen(void)
{
    InvalidateRect(rootWnd, (void far *)0, 1);
    UpdateWindow(rootWnd);
}

extern void far pascal ScrollWindow(int window, int dx, int dy,
                                    struct WinRect far *rect,
                                    struct WinRect far *clip);
extern int far pascal ValidateRgn(int window, int region);

void far GBoxMove(int x1, int y1, int x2, int y2, int nx, int ny)
{
    struct WinRect box;
    struct WinRect clip;
    int region;

    region = CreateRectRgn(0, 0, 10, 10);
    box.left = x1;
    box.right = x2;
    box.top = y1;
    box.bottom = y2;
    clip.top = y1;
    clip.bottom = y2;
    clip.left = x1;
    clip.right = x2;
    ScrollWindow(clipWind, nx - x1, ny - y1, &box, &clip);
    GetUpdateRgn(clipWind, region, 0);
    ValidateRgn(clipWind, region);
    UpdateWindow(clipWind);
    DeleteObject(region);
}

struct PicBlock {
    unsigned int unknown0;
    unsigned int size;
    unsigned char data[1];
};

extern void far WinPrintf(char far *format, ...);
extern void far UnpackInit(void far *src, unsigned size);
extern int far Unpack(void far *dest, unsigned int size);

void far GUnpackPic(void far *dest, unsigned int far *handleOut, unsigned int handle)
{
    struct PicBlock far *block;
    void far *buf;
    unsigned int savedWord;

    block = (struct PicBlock far *)mem_Lock(handle);
    savedWord = block->size;
    buf = (void far *)mem_Lock(*handleOut = mem_Alloc(savedWord, 1, "dst"));
    UnpackInit((void far *)((unsigned long)block + 4), savedWord);
    Unpack(dest, 12);

    WinPrintf("GUnpackPic(%u)(%u)\n", savedWord, Unpack(buf, savedWord - 16));
    mem_Unlock(handle);
    mem_Unlock(*handleOut);
}

struct BitmapHeader {
    unsigned kind;
    unsigned char flags;
    unsigned char reserved[5];
    int width, height;
};
extern unsigned far db_LoadObject(int, int, int);
extern void far db_ReleaseHandle(unsigned);
extern void far CopyMaskBitmap2(void huge *, void huge *, int, int, int, int, int, int);

void far DrawBitMapToBuffer(unsigned char huge *dest, int x, int y, int height,
                            int width, int objectNumber, int far *heightOut, int far *widthOut)
{
    unsigned h, unpacked;
    struct BitmapHeader far *resource;
    struct BitmapHeader header;
    unsigned char huge *bits;

    h = db_LoadObject(objectNumber, 2, 1);
    resource = mem_Lock(h);
    if (resource->kind == 0xffffU) {
        GUnpackPic(&header, &unpacked, h);
        bits = mem_Lock(unpacked);
        switch (header.kind) {
        case 0:
            if (!(displayType & 1)) {
                if (!(header.flags & 0x80))
                    ConvertBitmap2(dest, bits, height, width,
                        header.height, header.width, x, height - header.height - y);
                else
                    CopyBitmap2(dest, bits, height, width,
                        header.height, header.width, x, height - header.height - y);
            } else
                CopyMonoBitmap(dest, bits, height, width,
                        header.height, header.width, x, height - header.height - y);
            break;
        case 3:
            if (!(displayType & 1)) {
                if (!(header.flags & 0x80))
                    ConvertMaskBitmap2(dest, bits, height, width,
                        header.height, header.width, x, height - header.height - y);
                else
                    CopyMaskBitmap2(dest, bits, height, width,
                        header.height, header.width, x, height - header.height - y);
            } else
                CopyMonoMaskBitmap(dest, bits, height, width,
                        header.height, header.width, x, height - header.height - y);
            break;
        }
        mem_Unlock(unpacked);
        mem_Free(unpacked);
        *widthOut = header.width;
        *heightOut = header.height;
    } else {
        struct BitmapHeader far *pic = resource;
        switch (pic->kind) {
        case 0:
            if (!(displayType & 1)) {
                if (!(pic->flags & 0x80))
                    ConvertBitmap2(dest, (unsigned char huge *)((unsigned long)pic + 12), height, width,
                        pic->height, pic->width, x, height - pic->height - y);
                else
                    CopyBitmap2(dest, (unsigned char huge *)((unsigned long)pic + 12), height, width,
                        pic->height, pic->width, x, height - pic->height - y);
            } else
                CopyMonoBitmap(dest, (unsigned char huge *)((unsigned long)pic + 12), height, width,
                        pic->height, pic->width, x, height - pic->height - y);
            break;
        case 3:
            if (!(displayType & 1)) {
                if (!(pic->flags & 0x80))
                    ConvertMaskBitmap2(dest, (unsigned char huge *)((unsigned long)pic + 12), height, width,
                        pic->height, pic->width, x, height - pic->height - y);
                else
                    CopyMaskBitmap2(dest, (unsigned char huge *)((unsigned long)pic + 12), height, width,
                        pic->height, pic->width, x, height - pic->height - y);
            } else
                CopyMonoMaskBitmap(dest, (unsigned char huge *)((unsigned long)pic + 12), height, width,
                        pic->height, pic->width, x, height - pic->height - y);
            break;
        }
        *widthOut = pic->width;
        *heightOut = pic->height;
    }
    mem_Unlock(h);
    db_ReleaseHandle(h);
}

extern int far captureWnd;
extern int far activeAppFlag;
extern int far pascal IsIconic(int window);
extern int far pascal SetCapture(int window);
extern int far pascal GetCapture(void);

int far MySetCapture(int window)
{
    register int captured;

    captureWnd = window;
    captured = (activeAppFlag && !IsIconic(mainRootWnd))
        ? SetCapture(window) : GetCapture();
    if (captured != 0 && GetProp(captured, "INDEX") != 0)
        return captured;
    return 0;
}

extern void far pascal ReleaseCapture(void);

void MyReleaseCapture(void)
{
    captureWnd = 0;
    if (activeAppFlag)
        ReleaseCapture();
}

int MyGetCapture(void)
{
    return captureWnd;
}

static unsigned long far monoColors[2] = {0, 0xFFFFFFUL};

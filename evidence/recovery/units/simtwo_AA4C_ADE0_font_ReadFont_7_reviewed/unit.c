/* Read Macintosh bitmap fonts and render glyphs into the shared buffer. */
typedef struct _iobuf FILE;

struct Font {
    int fontType;
    int firstChar;
    int lastChar;
    int widMax;
    int kernMax;
    int nDescent;
    int fRectWidth;
    int fRectHeight;
    int owTLoc;
    int ascent;
    int descent;
    int leading;
    int rowWords;
    char far *image;
    int far *locTable;
    int far *owTable;
    int proportional;
    int missing;
};

extern int near buffer_max_height;
extern int near buffer_max_width;

int near buffer_max_width = 80;
int near buffer_max_height = 16;

extern unsigned far fread(void far *buf, unsigned size, unsigned count, FILE far *fp);

static void far font_read_big_endian_words(int far *p, int count, FILE far *fp)
{
    unsigned w;
    int i;
    unsigned char ch1;
    unsigned char ch2;

    fread(p, count, 2, fp);
    for (i = 0; i < count; i++) {
        w = *p;
        ch1 = (unsigned char)w;
        ch2 = (unsigned char)(w >> 8);
        w = ((unsigned)ch1 << 8) + ch2;
        *p++ = w;
    }
}

extern char far * far mem_malloc(unsigned size, char far *name);
extern FILE far * far fopen(char far *name, char far *mode);
extern void far mem_free(void far *p);
extern int far fclose(FILE far *fp);

int far _font_StringWidth(unsigned char far *s, struct Font far *font);

struct Font far * far font_ReadFont(char far *name)
{
    FILE far *fp;
    struct Font far *font;
    int count;
    int size;

    font = (struct Font far *)mem_malloc(0x2a, "FontHeader");
    if (font == 0)
        return 0;
    fp = fopen(name, "rb");
    if (fp == 0) {
        mem_free(font);
        return 0;
    }
    font_read_big_endian_words((int far *)font, 13, fp);
    if (font->fRectHeight > buffer_max_height) {
        mem_free(font);
        return 0;
    }
    count = font->lastChar - font->firstChar + 3;
    size = font->rowWords * font->fRectHeight * 2;
    font->image = mem_malloc(size, "FONTIMAGE");
    font->locTable = (int far *)mem_malloc(count * 2, "locTable");
    font->owTable = (int far *)mem_malloc(count * 2, "owTable");
    fread(font->image, size, 1, fp);
    font_read_big_endian_words(font->locTable, count, fp);
    font_read_big_endian_words(font->owTable, count, fp);
    fclose(fp);
    font->proportional = (font->fontType & 0x2000) == 0;
    font->missing = font->lastChar - font->firstChar + 1;
    return font;
}

struct Font far * far font_DumpFont(struct Font far *font)
{
    if (font == 0)
        return 0;
    if (font->image)
        mem_free(font->image);
    if (font->locTable)
        mem_free(font->locTable);
    if (font->owTable)
        mem_free(font->owTable);
    if (font)
        mem_free(font);
    return 0;
}

extern unsigned far _fstrlen(char far *s);

struct Bitmap {
    int width; /* Used pixel columns; font_MakeImage writes the text advance. */
    int height; /* Used pixel rows; font_MakeImage writes font height minus one. */
    char far *bits; /* Raster storage, assigned by font_output; mono rows use ceil(width/8) bytes. */
};

extern struct Bitmap far out_buffer;
extern void far ClearBuffer(char far *buf, int size);
extern int far source_bitmap_width;
extern int far dest_bitmap_width;
extern void far DrawChar(char far *, char far *, int, int, int, int);

int far _font_StringWidth(unsigned char far *s, struct Font far *font)
{
    char c;
    int extra;
    int i;
    int result;

    i = 0;
    result = 0;
    if (font->proportional) {
        if (font->kernMax < 0)
            extra = 1;
        else
            extra = 0;
        while (s[i]) {
            if (font->owTable[s[i]] != -1) {
                result += (unsigned char)font->owTable[s[i]];
                i++;
            } else {
                result += (unsigned char)font->owTable[font->missing];
                i++;
            }
            result += extra;
        }
    } else {
        result = _fstrlen(s) * font->widMax;
    }
    return result;
}

int far _font_CharWidth(int ch, struct Font far *font)
{
    int extra;
    int i;
    int result;

    i = 0;
    result = 0;
    ch &= 0xff;
    if (font->proportional) {
        if (font->kernMax < 0)
            extra = 1;
        else
            extra = 0;
        if (font->owTable[ch] != -1)
            result += (unsigned char)font->owTable[ch];
        else
            result += (unsigned char)font->owTable[font->missing];
        result += extra;
    } else {
        result = font->widMax;
    }
    return result;
}

int far _font_FontHeight(struct Font far *font)
{
    return font->fRectHeight - 1;
}

int far _font_LineHeight(struct Font far *font)
{
    return font->leading + font->fRectHeight - 1;
}

struct Bitmap far * far font_MakeImage(unsigned char far *s, int x, struct Font far *font)
{
    register int i;
    int xofs;
    int width;
    int edge;
    int pen;
    int glyphWidth;
    int kk;
    unsigned char ch;
    int sx;

    i = 0;
    pen = x;
    width = font->widMax;
    ClearBuffer(out_buffer.bits, buffer_max_width * buffer_max_height);
    source_bitmap_width = font->rowWords * 2;
    dest_bitmap_width = (_font_StringWidth(s, font) + x + 7) >> 3;
    out_buffer.height = font->fRectHeight;
    edge = (buffer_max_width << 3) - font->fRectWidth;
    for (i = 0; s[i] && pen < edge; i++) {
        ch = s[i];
        if (font->owTable[ch] == -1)
            ch = (unsigned char)font->missing;
        kk = (unsigned)font->owTable[ch] >> 8;
        if (font->proportional)
            width = (unsigned char)font->owTable[ch];
        sx = font->locTable[ch];
        glyphWidth = font->locTable[ch + 1] - sx;
        if (font->kernMax < 0) {
            xofs = 0;
            width++;
        } else {
            xofs = font->kernMax + kk;
        }
        DrawChar(font->image + source_bitmap_width, out_buffer.bits, glyphWidth, font->fRectHeight - 1, sx, pen + xofs);
        pen += width;
    }
    out_buffer.width = pen;
    out_buffer.height--;
    return &out_buffer;
}

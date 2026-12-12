/* Font selection, initialization and printing with a shared font array.
 *
 *
 */

struct OutBuffer {
    int width;
    int height;
    void far *image;
};
extern struct OutBuffer far out_buffer;
static void far * far fonts[10];
static unsigned char far fontBuffer[1288];
extern void far * far font_ReadFont(char far *name);
struct StrPos {
    int x;
    int y;
};
extern void far * near curFontPtr;
#define FONTARG void far *font
#define FONTTEST curFontPtr == 0
#define FONTPASS curFontPtr
extern struct StrPos far lastStrPos;
extern void far GPutStr(int x, int y, char far *text);
extern void far font_MakeImage(char far *text, int mode, FONTARG);
extern void far GPutImgS(int x, int y, void far *image, int width, int height, int mode);

extern void far GSetBigFont(void);
extern void far GSetSmallFont(void);
void far font_SetFont(int fontNumber)
{
    int number = fontNumber;
    switch (number) {
    case 0: GSetBigFont(); curFontPtr = 0; break;
    case 1: GSetSmallFont(); curFontPtr = 0; break;
    default:
        if (number > 5 || number < 0) number = 2;
        curFontPtr = fonts[number - 2];
        break;
    }
}
void far font_InitFonts(void)
{
    out_buffer.image = fontBuffer;
    fonts[0] = font_ReadFont("font1");
    fonts[1] = font_ReadFont("font2");
    fonts[2] = font_ReadFont("font3");
    fonts[3] = font_ReadFont("font4");
    fonts[4] = font_ReadFont("font5");
    fonts[5] = font_ReadFont("font6");
}

void far font_PrintStr(int x, int y, char far *text)
{
    if (*text == 0) {
        lastStrPos.x = x;
        lastStrPos.y = y;
        return;
    }
    if (FONTTEST) {
        GPutStr(x, y, text);
        return;
    }
    font_MakeImage(text, 0, FONTPASS);
    GPutImgS(x, y, out_buffer.image, out_buffer.width, out_buffer.height, 1);
    lastStrPos.x = x + out_buffer.width;
    lastStrPos.y = y;
}

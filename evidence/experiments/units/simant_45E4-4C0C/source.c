/* Win16 device and logical palettes. */
typedef unsigned char Byte;
typedef unsigned long Color;
typedef struct { Byte red, green, blue, flags; } Entry;
typedef struct { Byte first, count; Color colors[16]; } ColorTable;
typedef struct { unsigned version, count; Entry entries[1]; } LogicalPalette;

/* The green shift is evaluated as a DWORD in both emitted loops. */
#define RGB(r,g,b) ((Color)(((Byte)(r) | ((Color)(Byte)(g) << 8)) | ((Color)(Byte)(b) << 16)))
#define GAME __based(__segname("SIMANT_DATA_GROUP"))
extern unsigned near rootWnd;
extern unsigned near paletteH;
extern int far paletteFlag;
extern Entry GAME rgb[16];
extern Entry far egargb[16];
extern int far sysColor[19];
extern Color GAME colorValue[19];
static Color near oldSystemColors[19];

extern int far pascal Escape(unsigned, int, int, void far *, void far *);
extern unsigned far pascal GetDC(unsigned);
extern int far pascal ReleaseDC(unsigned, unsigned);
extern unsigned far pascal GetDesktopWindow(void);
extern int far pascal GetDeviceCaps(unsigned, int);
extern unsigned far pascal SetSystemPaletteUse(unsigned, unsigned);
extern Color far pascal GetSysColor(int);
extern int far pascal SetSysColors(int, int far *, Color far *);
extern unsigned far pascal SelectPalette(unsigned, unsigned, int);
extern int far pascal UnrealizeObject(unsigned);
extern unsigned far pascal CreatePalette(LogicalPalette far *);
extern int far pascal DeleteObject(unsigned);
extern void far * far calloc(unsigned, unsigned);
extern void far free(void far *);
void far InitPalette(void);

int far SetDevicePalette(unsigned dc, int first, int count, Entry far *colors)
{
    int n;
    ColorTable table;

    n = 4;
    if (!Escape(dc, 8, sizeof n, &n, 0))
        return 0;
    if (colors) {
        table.first = first;
        table.count = count;
        for (n = 0; n < count; ++n)
            table.colors[n] = RGB(colors[n].red, colors[n].green, colors[n].blue);
        Escape(dc, 4, sizeof table, &table, 0);
    } else {
        Escape(dc, 4, 0, 0, 0);
    }
    return 1;
}

void far SetUpPalette(int initialize)
{
    unsigned dc, oldPalette;
    int i, escape;

    if (!rootWnd)
        return;
    dc = GetDC(0);
    /* Both low-depth paths set system colors regardless of Escape support. */
    if (paletteFlag && GetDeviceCaps(dc, 12) < 8 && GetDeviceCaps(dc, 14) < 8) {
        i = 4;
        if (initialize) {
            if (Escape(dc, 8, sizeof i, &i, 0))
                SetDevicePalette(dc, 0, 16, rgb);
            else if (GetDeviceCaps(dc, 38) & 0x100) {
                SetSystemPaletteUse(dc, 2);
            }
            for (i = 0; i < 19; ++i)
                oldSystemColors[i] = GetSysColor(sysColor[i]);
            SetSysColors(19, sysColor, colorValue);
        } else {
            if (Escape(dc, 8, sizeof i, &i, 0))
                SetDevicePalette(dc, 0, 0, 0);
            else if (GetDeviceCaps(dc, 38) & 0x100) {
                SetSystemPaletteUse(dc, 1);
            }
            SetSysColors(19, sysColor, oldSystemColors);
        }
    } else {
        escape = 4;
        Escape(dc, 8, sizeof escape, &escape, 0);
        escape = 5;
        Escape(dc, 8, sizeof escape, &escape, 0);
    }
    InitPalette();
    oldPalette = SelectPalette(dc, paletteH, 0);
    UnrealizeObject(paletteH);
    SelectPalette(dc, oldPalette, 0);
    ReleaseDC(0, dc);
}

unsigned long MyPow(unsigned long b, unsigned long n)
{
    unsigned long v, i;

    if (n == 0)
        return 1;
    v = 1;
    for (i = 1; i <= n; i++)
        v *= b;
    return v;
}

#define SET_ENTRY(to, from) { \
    (to).red = (from).red; \
    (to).green = (from).green; \
    (to).blue = (from).blue; \
    (to).flags = 4; \
}

void far InitPalette(void)
{
    unsigned dc;
    unsigned long count;
    LogicalPalette far *palette;
    int i;

    if (paletteH)
        return;
    dc = GetDC(GetDesktopWindow());
    count = MyPow(2, GetDeviceCaps(dc, 12) * GetDeviceCaps(dc, 14));
    if (count > 20 && (GetDeviceCaps(dc, 38) & 0x100)) {
        count -= 20;
        palette = calloc(1, sizeof(LogicalPalette) + (unsigned)count * sizeof(Entry));
        palette->version = 0x300;
        palette->count = (unsigned)count;
        for (i = 0; i < (int)count; ++i)
            SET_ENTRY(palette->entries[i], rgb[i % 15])
        for (i = 0; i < 16; ++i) {
            SET_ENTRY(palette->entries[i], rgb[i])
            SET_ENTRY(palette->entries[count - 1 - i], rgb[15 - i])
        }
        if (count >= 32) {
            for (i = 0; i < 16; ++i) {
                SET_ENTRY(palette->entries[16 + i], egargb[i])
                SET_ENTRY(palette->entries[count - 17 - i], egargb[15 - i])
            }
        }
    } else {
        palette = calloc(1, sizeof(LogicalPalette) + 16 * sizeof(Entry));
        palette->version = 0x300;
        palette->count = 16;
        for (i = 0; i < 16; ++i)
            SET_ENTRY(palette->entries[i], rgb[i])
    }
    paletteH = CreatePalette(palette);
    free(palette);
    ReleaseDC(GetDesktopWindow(), dc);
}

void ClosePalette(void)
{
    if (paletteH) {
        DeleteObject(paletteH);
        paletteH = 0;
    }
}

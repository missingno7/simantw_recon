/* SIMANT_MODULE B324. Caste and behavior controls. */
#define PIC_TRIANGLE_KNOB 0x578
#define PIC_KEEP_CURRENT 0x8000
#define WIN_BEHAVIOR 0x1200
#define OBJ_BEHAVIOR_HELP (WIN_BEHAVIOR | 0x3)
#define OBJ_BEHAVIOR_MANUAL (WIN_BEHAVIOR | 0x5)
#define OBJ_BEHAVIOR_FIRST_PRESET (WIN_BEHAVIOR | 0x6)
#define OBJ_BEHAVIOR_TRIANGLE (WIN_BEHAVIOR | 0xd)
#define OBJ_BEHAVIOR_HELP_PICTURE (WIN_BEHAVIOR | 0xe)
#define WIN_CASTE 0x1300
#define OBJ_CASTE_HELP (WIN_CASTE | 0x3)
#define OBJ_CASTE_MANUAL (WIN_CASTE | 0x5)
#define OBJ_CASTE_FIRST_PRESET (WIN_CASTE | 0x6)
#define OBJ_CASTE_TRIANGLE (WIN_CASTE | 0xd)
#define OBJ_CASTE_HELP_PICTURE (WIN_CASTE | 0xe)
#define WIN_ID_MASK 0xff00

struct Rect { int left, top, right, bottom; };
struct Pt { int x, y; };
struct Bitmap { int width, height; };
struct TriPoints {
    int apexX;
    int apexY;
    int leftX;
    int leftY;
    int rightX;
    int rightY;
};

struct TriLevel {
    unsigned frac;
    unsigned mid;
    unsigned weight;
};

struct CtlMsg {
    char pad[8];
    struct Pt pt;
    int code;
};

typedef unsigned Handle;

char near casteColors[4] = { 45, 44, 41, 0 };
char near modeColors[4] = { 42, 43, 46, 0 };
/* Selected caste triangle preset slot, initially 0; ProcCasteEvent
 * selects 0..2, saving the old six-byte triple before loading the new one.
 * This selection word itself is not in SaveRec.
 */
int near casteSet = 0;
/* Selected activity triangle preset slot, initially 0; ProcModeEvent
 * selects 0..2 and saves/loads six-byte triples in modeSetLevels.
 * This selection word itself is not in SaveRec.
 */
int near modeSet = 0;
static int near lastLevels[8] = { 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000, 0x8000 };
static int near modePercent = 1;
static int near castePercent = 1;

Handle near modeBitmap = 0;
Handle near casteBitmap = 0;

extern void far win_GetObjRect(int obj, struct Rect far *rect);
extern struct TriLevel far casteLevels;
extern struct TriLevel far modeLevels;
extern unsigned far triWidth;
extern unsigned far triWidthR;
extern unsigned far triWidthL;
extern unsigned far triHeight;
extern long far leftYSlope;

/*
 * Derive triangle vertices, dimensions and an 8-bit fractional side slope from the control
 * object's pixel rectangle.
 */
void far InitTriVars(int obj, struct TriPoints far *tri)
{
    struct Rect rect;
    unsigned half;

    win_GetObjRect(obj, &rect);
    triWidth = rect.right - rect.left;
    half = triWidth >> 1;
    triWidthR = half;
    triWidthL = half;
    triHeight = rect.bottom - rect.top;
    leftYSlope = ((long)half << 8) / (long)triHeight;
    tri->apexX = half + rect.left;
    tri->apexY = rect.top;
    tri->leftY = tri->rightY = rect.bottom;
    tri->leftX = rect.left;
    tri->rightX = rect.right;
}

extern struct TriPoints far casteVerts;
void far SetTriLatPoint(struct TriLevel far *level, struct TriPoints far *tri, struct Pt far *out);
extern struct Pt far casteKnobPnt;
void far win_CasteControlClosed(void);

/*
 * Recompute caste-control geometry and knob position, discarding the previous knob
 * animation.
 */
void far win_CasteControlChanged(void)
{
    InitTriVars(OBJ_CASTE_TRIANGLE, &casteVerts);
    SetTriLatPoint(&casteLevels, &casteVerts, &casteKnobPnt);
    win_CasteControlClosed();
}

extern struct TriPoints far modeVerts;
extern struct Pt far modeKnobPnt;
void far win_ModeControlClosed(void);

/*
 * Recompute behavior-control geometry and knob position, discarding the previous knob
 * animation.
 */
void far win_ModeControlChanged(void)
{
    InitTriVars(OBJ_BEHAVIOR_TRIANGLE, &modeVerts);
    SetTriLatPoint(&modeLevels, &modeVerts, &modeKnobPnt);
    win_ModeControlClosed();
}

extern Handle far modeAnimHandle, casteAnimHandle;
extern int far modeAnimObj, casteAnimObj;
extern struct Pt far knobSize;
extern unsigned char near displayType;
extern int near win_hwnd[];
extern void far *mem_Lock(Handle handle);
extern int far mem_Unlock(Handle handle);
extern void far win_Recalc(int win);
extern void far gr_BitMapSize(struct Pt far *size, int id);
extern long far BitmapImageSize(int width, int height, int depth);
extern Handle far mem_Alloc(unsigned long bytes, int kind, char far *name);
extern void far win_MakeObjInvisible(int obj);
extern Handle far hanim_MakeAnimSet(void);
extern int far hanim_AddAnimObject(Handle h, int x, int y, int pic, int pri);
extern void far hanim_SetObjectPos(int x, int y, int pic, Handle h, int id, int pri);
extern void far hanim_RenderAnimSet(Handle h, int win, int x, int y, void far *pixels, int width, int height);
extern void far hanim_RemoveAnimSet(Handle h);
extern void far win_InvalidateObject(int obj);
extern void far pascal UpdateWindow(int hwnd);
extern void far pascal ScreenToClient(int hwnd, struct Pt far *pt);
extern void far MSClipStart(int hwnd);
extern void far MSClipEnd(void);
extern void far DoFastBitmap(int x, int y, int width, int height, void far *bits, int flags);
extern void far DoFastMonoBitmap(int x, int y, int width, int height, void far *bits);
extern void far DrawBitMapToBuffer(void far *buffer, int left, int top, int height, int width,
                                    int bitmap, int far *rowBytes, int far *planes);
void far DrawControlLevels(int win, int unused, int percent);

extern void far win_MakeGroupInvisible(int win, int group);

void far UpdateCasteWindow(void)
{
    struct Rect rect;
    struct Bitmap far *bits;

    bits = mem_Lock(casteBitmap);
    win_GetObjRect(WIN_CASTE + 2, &rect);
    SetTriLatPoint(&casteLevels, &casteVerts, &casteKnobPnt);
    if (!casteAnimHandle) {
        casteAnimHandle = hanim_MakeAnimSet();
        casteAnimObj = hanim_AddAnimObject(casteAnimHandle, casteKnobPnt.x - knobSize.x / 2,
                                   casteKnobPnt.y - knobSize.y / 2, PIC_TRIANGLE_KNOB, 0);
    } else
        hanim_SetObjectPos(casteKnobPnt.x - knobSize.x / 2, casteKnobPnt.y - knobSize.y / 2,
                    PIC_KEEP_CURRENT, casteAnimHandle, casteAnimObj, 0x8000);
    hanim_RenderAnimSet(casteAnimHandle, WIN_CASTE, rect.left, rect.top,
                        bits + 1, bits->width, bits->height);
    mem_Unlock(casteBitmap);
    win_InvalidateObject(WIN_CASTE + 9);
    win_InvalidateObject(WIN_CASTE + 10);
    win_InvalidateObject(WIN_CASTE + 11);
    win_InvalidateObject(WIN_CASTE + 12);
    UpdateWindow(win_hwnd[19]);
}

void far UpdateModeWindow(void)
{
    struct Rect rect;
    struct Bitmap far *bits;

    bits = mem_Lock(modeBitmap);
    win_GetObjRect(WIN_BEHAVIOR + 2, &rect);
    SetTriLatPoint(&modeLevels, &modeVerts, &modeKnobPnt);
    if (!modeAnimHandle) {
        modeAnimHandle = hanim_MakeAnimSet();
        modeAnimObj = hanim_AddAnimObject(modeAnimHandle, modeKnobPnt.x - knobSize.x / 2,
                                   modeKnobPnt.y - knobSize.y / 2, PIC_TRIANGLE_KNOB, 0);
    } else
        hanim_SetObjectPos(modeKnobPnt.x - knobSize.x / 2, modeKnobPnt.y - knobSize.y / 2,
                    PIC_KEEP_CURRENT, modeAnimHandle, modeAnimObj, 0x8000);
    hanim_RenderAnimSet(modeAnimHandle, WIN_BEHAVIOR, rect.left, rect.top,
                        bits + 1, bits->width, bits->height);
    mem_Unlock(modeBitmap);
    win_InvalidateObject(WIN_BEHAVIOR + 9);
    win_InvalidateObject(WIN_BEHAVIOR + 10);
    win_InvalidateObject(WIN_BEHAVIOR + 11);
    win_InvalidateObject(WIN_BEHAVIOR + 12);
    UpdateWindow(win_hwnd[18]);
}
extern void far win_Open(int win);

/*
 * Refresh caste triangle geometry before opening its allocation window.
 */
void far OpenCasteWindow(void)
{
    struct Pt size;

    win_Recalc(WIN_CASTE);
    if (!modeBitmap) {
        gr_BitMapSize(&size, 0x120c);
        casteBitmap = mem_Alloc(((displayType & 1) == 0
                    ? BitmapImageSize(size.x, size.y, 4)
                    : BitmapImageSize(size.x, size.y, 1)) + 4, 1, "castebuf");
    }
    win_CasteControlChanged();
    win_MakeObjInvisible(WIN_CASTE + 2);
    win_Open(WIN_CASTE);
    UpdateCasteWindow();
    win_MakeGroupInvisible(WIN_CASTE, 4);
}

/*
 * Refresh behavior triangle geometry before opening its allocation window.
 */
void far OpenModeWindow(void)
{
    struct Pt size;

    win_Recalc(WIN_BEHAVIOR);
    if (!modeBitmap) {
        gr_BitMapSize(&size, 0x11f8);
        modeBitmap = mem_Alloc(((displayType & 1) == 0
                    ? BitmapImageSize(size.x, size.y, 4)
                    : BitmapImageSize(size.x, size.y, 1)) + 4, 1, "modebuf");
    }
    win_ModeControlChanged();
    win_MakeObjInvisible(WIN_BEHAVIOR + 2);
    win_Open(WIN_BEHAVIOR);
    UpdateModeWindow();
    win_MakeGroupInvisible(WIN_BEHAVIOR, 4);
}

extern void far clip_SetWin(int win);
extern void far DoWinHelp(int context);
extern int far CasteAuto;
extern void far win_SetGroupSelectedObj(int win, int group, int obj);
extern struct TriLevel far casteSetLevels[];
void far win_DrawCasteWindow(int flags);
int far IsPointInIsoTri(struct Pt far *pt, struct Rect far *r);
extern void far win_MakeGroupVisible(int win, int group);
extern int far memcmp(void far *a, void far *b, unsigned n);
void far BoundPointToTri(struct Pt far *pt, struct Rect far *r);
void far GetTriLatDist(struct TriLevel far *level, struct TriPoints far *tri, struct Pt far *pt);
extern void far GetMousePos(struct Pt far *pt);
extern int far StillDown(void);
void far cvtLevels2IdealCaste(int far *ideal);
extern int far IdealCaste[4];
extern void far clip_Off(void);

/*
 * Handle automatic/manual caste allocation, presets and triangle drags; persist
 * levels/presets and convert a completed drag into IdealCaste targets. Help and
 * count/percent display are also handled here.
 */
void far ProcCasteEvent(struct CtlMsg far *msg)
{
    struct Rect rect;
    struct Pt last;

    clip_SetWin(WIN_CASTE);
    switch (msg->code - OBJ_CASTE_HELP) {
    case 0:
        DoWinHelp(OBJ_CASTE_HELP_PICTURE);
        break;
    case 1:
        if (CasteAuto == 0) {
            CasteAuto = 1;
            win_MakeGroupInvisible(WIN_CASTE, 4);
        }
        break;
    case 3:
    case 4:
    case 5:
        win_SetGroupSelectedObj(WIN_CASTE, 3, OBJ_CASTE_MANUAL);
        casteSetLevels[casteSet] = casteLevels;
        casteSet = msg->code - OBJ_CASTE_FIRST_PRESET;
        casteLevels = casteSetLevels[casteSet];
        UpdateCasteWindow();
    case 2:
        if (CasteAuto) {
            CasteAuto = 0;
            win_MakeGroupVisible(WIN_CASTE, 4);
        }
        break;
    case 10:
        win_GetObjRect(OBJ_CASTE_TRIANGLE, &rect);
        if (!IsPointInIsoTri(&msg->pt, &rect))
            break;
        if (CasteAuto) {
            CasteAuto = 0;
            win_SetGroupSelectedObj(WIN_CASTE, 3, OBJ_CASTE_MANUAL);
            win_MakeGroupVisible(WIN_CASTE, 4);
        }
        last.x = -1;
        clip_SetWin(WIN_CASTE);
        do {
            if (memcmp(&last, &msg->pt, 4)) {
                last = msg->pt;
                BoundPointToTri(&msg->pt, &rect);
                GetTriLatDist(&casteLevels, &casteVerts, &msg->pt);
                UpdateCasteWindow();
            }
            GetMousePos(&msg->pt);
            ScreenToClient(win_hwnd[19], &msg->pt);
        } while (StillDown());
        casteSetLevels[casteSet] = casteLevels;
        cvtLevels2IdealCaste(IdealCaste);
        break;
    case 12:
    case 13:
    case 14:
        castePercent ^= 1;
        MSClipStart(win_hwnd[19]);
        DrawControlLevels(WIN_CASTE, 0, castePercent);
        MSClipEnd();
        break;
    }
    clip_Off();
}

extern int far ModeAuto;
extern struct TriLevel far modeSetLevels[];
void far win_DrawModeWindow(int flags);

/*
 * Handle automatic/manual behavior allocation, presets and triangle drags; persist
 * levels/presets used by colony strategy, with help and count/percent display toggles.
 */
void far ProcModeEvent(struct CtlMsg far *msg)
{
    struct Rect rect;
    struct Pt last;

    clip_SetWin(WIN_BEHAVIOR);
    switch (msg->code - OBJ_BEHAVIOR_HELP) {
    case 0:
        DoWinHelp(OBJ_BEHAVIOR_HELP_PICTURE);
        break;
    case 1:
        if (ModeAuto == 0) {
            ModeAuto = 1;
            win_MakeGroupInvisible(WIN_BEHAVIOR, 4);
        }
        break;
    case 3:
    case 4:
    case 5:
        win_SetGroupSelectedObj(WIN_BEHAVIOR, 3, OBJ_BEHAVIOR_MANUAL);
        modeSetLevels[modeSet] = modeLevels;
        modeSet = msg->code - OBJ_BEHAVIOR_FIRST_PRESET;
        modeLevels = modeSetLevels[modeSet];
        UpdateModeWindow();
    case 2:
        if (ModeAuto) {
            ModeAuto = 0;
            win_MakeGroupVisible(WIN_BEHAVIOR, 4);
        }
        break;
    case 10:
        win_GetObjRect(OBJ_BEHAVIOR_TRIANGLE, &rect);
        if (!IsPointInIsoTri(&msg->pt, &rect))
            break;
        if (ModeAuto) {
            ModeAuto = 0;
            win_SetGroupSelectedObj(WIN_BEHAVIOR, 3, OBJ_BEHAVIOR_MANUAL);
            win_MakeGroupVisible(WIN_BEHAVIOR, 4);
        }
        last.x = -1;
        clip_SetWin(WIN_BEHAVIOR);
        do {
            if (memcmp(&last, &msg->pt, 4)) {
                last = msg->pt;
                BoundPointToTri(&msg->pt, &rect);
                GetTriLatDist(&modeLevels, &modeVerts, &msg->pt);
                UpdateModeWindow();
            }
            GetMousePos(&msg->pt);
            ScreenToClient(win_hwnd[18], &msg->pt);
        } while (StillDown());
        modeSetLevels[modeSet] = modeLevels;
        break;
    case 12:
    case 13:
    case 14:
        modePercent ^= 1;
        MSClipStart(win_hwnd[18]);
        DrawControlLevels(WIN_BEHAVIOR, 0, modePercent);
        MSClipEnd();
        break;
    }
    clip_Off();
}

/*
 * Test a screen point against the triangle's sloping sides; the top is included and the
 * bottom row excluded.
 */
int far IsPointInIsoTri(struct Pt far *pt, struct Rect far *rect)
{
    int t;
    int b;
    int r;
    int l;
    int mid;
    int h;
    int v;

    t = rect->top;
    b = rect->bottom;
    r = rect->right;
    l = rect->left;
    mid = (r + l) / 2;
    h = pt->x;
    v = pt->y;
    if (v >= b || v < t)
        return 0;
    if ((long)(l - mid) * (v - b) / (long)(b - t) + l > h)
        return 0;
    if ((long)(mid - r) * (v - t) / (long)(t - b) + mid < h)
        return 0;
    return 1;
}

/*
 * Clamp a dragged screen point to the control triangle, using bottom-1 as its lowest row.
 */
void far BoundPointToTri(struct Pt far *pt, struct Rect far *r)
{
    int top;
    int bottom;
    int right;
    int left;
    int mid;
    int x;
    int y;
    int edge;

    top = r->top;
    bottom = r->bottom - 1;
    right = r->right;
    left = r->left;
    mid = (right + left) / 2;
    x = pt->x;
    y = pt->y;
    if (y > bottom)
        y = bottom;
    else if (y < top)
        y = top;
    edge = (long)(left - mid) * (y - bottom) / (long)(bottom - top) + left;
    if (edge > x)
        x = edge;
    else {
        edge = (long)(mid - right) * (y - top) / (long)(top - bottom) + mid;
        if (edge < x)
            x = edge;
    }
    pt->x = x;
    pt->y = y;
}

void far win_DrawModeWindow(int flags)
{
    struct Rect rect;
    struct Pt pos;
    struct Bitmap far *bits;

    if (flags & 1) {
        if (!modeAnimHandle)
            clip_SetWin(WIN_BEHAVIOR);
    }
    if (flags & 1) {
        if (modeBitmap) {
            bits = mem_Lock(modeBitmap);
            win_GetObjRect(WIN_BEHAVIOR + 2, &rect);
            pos.x = rect.left;
            pos.y = rect.top;
            if (!(displayType & 1))
                DoFastBitmap(pos.x, pos.y, bits->width, bits->height, bits + 1, 0);
            else
                DoFastMonoBitmap(pos.x, pos.y, bits->width, bits->height, bits + 1);
            mem_Unlock(modeBitmap);
        }
    }
    if (flags & 2)
        DrawControlLevels(WIN_BEHAVIOR, 0, modePercent);
}

void far win_ModeControlClosed(void)
{
    struct Pt size;
    int rowBytes, planes;
    struct Bitmap far *bits;

    if (modeAnimHandle) {
        hanim_RemoveAnimSet(modeAnimHandle);
        modeAnimHandle = 0;
    }
    if (modeBitmap) {
        gr_BitMapSize(&size, 0x11f8);
        bits = mem_Lock(modeBitmap);
        bits->width = size.x;
        bits->height = size.y;
        DrawBitMapToBuffer(bits + 1, 0, 0, size.y, size.x, 0x11f8, &rowBytes, &planes);
        mem_Unlock(modeBitmap);
    }
}

void far win_DrawCasteWindow(int flags)
{
    struct Rect rect;
    struct Pt pos;
    struct Bitmap far *bits;

    if (flags & 1) {
        if (!casteAnimHandle)
            clip_SetWin(WIN_CASTE);
    }
    if (flags & 1) {
        if (casteBitmap) {
            bits = mem_Lock(casteBitmap);
            win_GetObjRect(WIN_CASTE + 2, &rect);
            pos.x = rect.left;
            pos.y = rect.top;
            if (!(displayType & 1))
                DoFastBitmap(pos.x, pos.y, bits->width, bits->height, bits + 1, 0);
            else
                DoFastMonoBitmap(pos.x, pos.y, bits->width, bits->height, bits + 1);
            mem_Unlock(casteBitmap);
        }
    }
    if (flags & 2)
        DrawControlLevels(WIN_CASTE, 0, castePercent);
}

void far win_CasteControlClosed(void)
{
    struct Pt size;
    int rowBytes, planes;
    struct Bitmap far *bits;

    if (casteAnimHandle) {
        hanim_RemoveAnimSet(casteAnimHandle);
        casteAnimHandle = 0;
    }
    if (casteBitmap) {
        gr_BitMapSize(&size, 0x120c);
        bits = mem_Lock(casteBitmap);
        bits->width = size.x;
        bits->height = size.y;
        DrawBitMapToBuffer(bits + 1, 0, 0, size.y, size.x, 0x120c, &rowBytes, &planes);
        mem_Unlock(casteBitmap);
    }
}
extern void far font_SetFont(int font);
extern int far ModePopB[6];
extern int near CastePopB;
extern void far win_PrintfAtObj(int obj, char far *format, ...);
extern void far win_ClearObjToEOL(int obj);
extern int far ConvColor(int color);
extern void far GRectFill(struct Rect far *r, int color);
extern void far GSetAttrib(int fore, int back, int pattern);
extern void far GRectOutline(struct Rect far *r, int width);

/*
 * Draw three allocation bars and labels as percentages or scaled population counts from
 * unsigned 0..65535 weights.
 */
void far DrawControlLevels(int win, int unused, int percent)
{
    struct Rect rect;
    struct Rect r;
    char far *colors;
    unsigned far *levels;
    int h;
    long total;
    int w;
    int i;
    int obj;
    long val;
    int color;

    font_SetFont(4);
    win_GetObjRect((win & WIN_ID_MASK) + 12, &rect);
    w = (rect.right - rect.left) / 5;
    h = rect.bottom - rect.top;
    if (win == WIN_BEHAVIOR) {
        levels = (unsigned far *)&modeLevels;
        colors = modeColors;
        total = (long)ModePopB[2] + ModePopB[1] + ModePopB[0];
    } else {
        levels = (unsigned far *)&casteLevels;
        colors = casteColors;
        total = CastePopB;
    }
    for (i = 0; i < 3; i++) {
        obj = (win & WIN_ID_MASK) + i + 9;
        if (percent) {
            val = (100L * levels[i] + 0x3fff) / 0xffff;
            win_PrintfAtObj(obj, "%-ld%%", val);
        } else {
            val = (levels[i] * (unsigned long)total + 0x3fff) / 0xffff;
            win_PrintfAtObj(obj, "%-ld", val);
        }
        win_ClearObjToEOL(obj);
        r.left = w * i * 2 + rect.left;
        r.right = r.left + w - 1;
        r.bottom = rect.bottom - 1;
        r.top = (long)levels[i] * h / -65535L + r.bottom;
        if (r.top + 1 < r.bottom) {
            color = colors[i];
            GRectFill(&r, color);
            GSetAttrib(ConvColor(15), ConvColor(15), 0);
            r.right++;
            r.bottom++;
            GRectOutline(&r, 1);
        } else
            r.top = rect.bottom;
        r.bottom = r.top - 1;
        r.top = rect.top - 1;
        GRectFill(&r, ConvColor(0) | 0x40);
    }
    font_SetFont(0);
}

/*
 * Convert caste triangle weights into four percentage targets, splitting the apex
 * allocation equally between the last two targets.
 */
void far cvtLevels2IdealCaste(int far *ideal)
{
    ideal[0] = (100UL * (&casteLevels.frac)[1] + 0x3fff) / 0xffff;
    ideal[1] = (100UL * (&casteLevels.frac)[2] + 0x3fff) / 0xffff;
    ideal[2] = (50UL * (&casteLevels.frac)[0] + 0x3fff) / 0xffff;
    ideal[3] = (50UL * (&casteLevels.frac)[0] + 0x3fff) / 0xffff;
}

/*
 * Convert a control point to three unsigned weights summing to 65535, with special
 * handling near the triangle apex and edges.
 */
void far GetTriLatDist(struct TriLevel far *level, struct TriPoints far *tri, struct Pt far *pt)
{
    int dx;
    int dy;
    int row;
    unsigned w;

    dx = pt->x - tri->leftX;
    dy = pt->y - tri->apexY;
    if ((unsigned)dy > triHeight - 2)
        level->frac = 0;
    else
        level->frac = (long)(triHeight - dy - 2) * 0xffffL / (long)(triHeight - 2);
    w = (unsigned long)level->frac * triWidthL / 0xffffUL;
    row = triWidth - w * 2;
    if (row <= 2) {
        level->weight = level->mid = 0;
        return;
    }
    if (dx - (int)w >= row - 2)
        level->weight = 0xffff - level->frac;
    else if (dx - (int)w <= 2)
        level->weight = 0;
    else
        level->weight = (0xffffL - level->frac) * (long)(dx - (int)w) / (long)(row - 2);
    level->mid = 0xffff - level->weight - level->frac;
}

/*
 * Project unsigned triangle weights back to a screen knob center using the current shared
 * triangle geometry.
 */
void far SetTriLatPoint(struct TriLevel far *level, struct TriPoints far *tri, struct Pt far *out)
{
    unsigned w;
    int row;

    out->y = (triHeight - 2) * (0xffffUL - level->frac) / 0xffffUL + tri->apexY;
    w = (unsigned long)triWidthL * level->frac / 0xffffUL;
    row = triWidth - w * 2;
    if (level->frac == 0xffff || row < 3)
        out->x = tri->apexX + 2;
    else
        out->x = (long)(row - 3) * level->weight / (long)(0xffffU - level->frac) + tri->leftX + w + 2;
}

extern int far ShowPercentMode;
extern int far ShowPercentCaste;
extern int far modeButtonState;
extern int far casteButtonState;
extern int far modeLevelDefaults[3];
extern int far casteLevelDefaults[3];

/*
 * Initialize automatic allocation, display flags, default triangle weights and first
 * presets, rebuild geometry, and derive the saved IdealCaste targets.
 */
void far initControls(void)
{
    struct Rect rect;
    int i;

    gr_BitMapSize(&knobSize, PIC_TRIANGLE_KNOB);
    win_GetObjRect(OBJ_BEHAVIOR_TRIANGLE, &rect);
    ModeAuto = 1;
    CasteAuto = 1;
    ShowPercentMode = 1;
    ShowPercentCaste = 1;
    modeButtonState = -1;
    casteButtonState = -1;
    for (i = 0; i < 3; i++) {
        (&modeLevels.frac)[i] = modeLevelDefaults[i];
        (&modeSetLevels[0].frac)[i] = modeLevelDefaults[i];
        (&casteLevels.frac)[i] = casteLevelDefaults[i];
        (&casteSetLevels[0].frac)[i] = casteLevelDefaults[i];
    }
    win_ModeControlChanged();
    win_CasteControlChanged();
    cvtLevels2IdealCaste(IdealCaste);
}

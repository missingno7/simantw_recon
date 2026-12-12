/*
 * winObjStr is the window library's 23-entry far-pointer table followed by
 * its packed object-kind/format strings. Each pointer names its string within
 * this public object. The final NUL is the following byte in the same DGROUP
 * contribution; later diagnostic literals belong to code members.
 */
struct WindowObjectStringTable {
    char far *entry[23];
    char text[178];
};

struct WindowObjectStringTable near winObjStr = {
    {
        (char far *)&winObjStr.text[0],
        (char far *)&winObjStr.text[9],
        (char far *)&winObjStr.text[14],
        (char far *)&winObjStr.text[24],
        (char far *)&winObjStr.text[29],
        (char far *)&winObjStr.text[34],
        (char far *)&winObjStr.text[41],
        (char far *)&winObjStr.text[48],
        (char far *)&winObjStr.text[56],
        (char far *)&winObjStr.text[64],
        (char far *)&winObjStr.text[71],
        (char far *)&winObjStr.text[76],
        (char far *)&winObjStr.text[81],
        (char far *)&winObjStr.text[87],
        (char far *)&winObjStr.text[96],
        (char far *)&winObjStr.text[101],
        (char far *)&winObjStr.text[109],
        (char far *)&winObjStr.text[119],
        (char far *)&winObjStr.text[129],
        (char far *)&winObjStr.text[141],
        (char far *)&winObjStr.text[150],
        (char far *)&winObjStr.text[159],
        (char far *)&winObjStr.text[169]
    },
    "Backdrop\0Area\0Rectangle\0Menu\0List\0Button\0Bitmap\0"
    "HSlider\0VSlider\0String\0Text\0Line\0Title\0BmButton\0"
    "Poly\0Outline\0FormatStr\0FormatBut\0FormatTitle\0"
    "HOutline\0VOutline\0HBackdrop\0VBackdrop"
};

static char near WinObjStringEnd = 0;

/* Window drawing, object rendering and title updates. */
struct Rect { int left, top, right, bottom; };
struct Pt { int x, y; };
struct Obj {
    struct Rect rect, layout;
    int ref[4], mode[4];
    unsigned char group;
    char type;
    int record_bytes;
    unsigned flags;
    char palette, altPalette;
    int payload28;
    char far * far *text_handle;
    char format[1];
};
struct Win {
    struct Rect rect;
    int reserved[2];
    int count, index;
    int args[4], extra[2];
    unsigned flags;
    int padding[7];
    struct Obj far *objs[256];
};
extern struct Win far * near win_handles[];
extern void far win_LockWin(int);
extern void far win_UnlockWin(int);
extern void far win_LockWinHigh(int);
extern void far Punt(char far *, ...);
extern int far PointInRect(struct Pt far *, struct Rect far *);
extern void far GRectInv(void far *);
extern void far GRectFill(struct Rect far *, int);
extern int near _foreColor;
extern int near _backColor;
struct Sides {
    unsigned char left : 1;
    unsigned char top : 1;
    unsigned char right : 1;
    unsigned char bottom : 1;
};

extern int far font_FontHeight(void);
extern int far font_StringWidth(char far *text);
extern void far font_PrintStr(int x, int y, char far *text);
extern void far font_SetFont(int font);
extern void far GRectOutline(struct Rect far *rect, int width);
extern void far GRectPartialMixedOutline(struct Rect far *rect, int width, struct Sides sides, int light, int dark);
extern char near displayType;
extern char near fontHeight;
extern int far win_RESEDFlag;
extern int far ribbonBarHeight;
extern struct Pt far lastStrPos;
extern char far win_colors[][6];
extern void far GBoxFill(int,int,int,int,int);
extern void far GPatBox(int,int,int,int,int);
extern void far GSetAttrib(int,int,int);
extern char far *win_ObjAddr(int);
extern void far win_GetObjRect(int,struct Rect *);
extern void far WinPrintf(char *,...);
extern void far clip_Push(void);
extern void far clip_SubInclude(char *);
extern void far clip_Pop(void);
extern void far win_DrawBitMapAtObj(struct Rect *, int);
extern char *strchr(const char *,int);
extern void (far * far win_drawHooks[])(int phase);
extern int near updateRgn;
extern int near win_hwnd[];
extern int far pascal RectInRegion(int,struct Rect *);
extern int far pascal SetWindowText(int,char *);

static char far *colorEntry;

#define OBJ_FLAG_SELECTED 4
#define OBJ_FLAG_CLIP_CONTENT 0x200
#define OBJ_FLAG_JUSTIFY_MASK 0x180

void far gr_JustifyStrInRect(struct Rect far *rect, char far *text, int mode)
{
    struct Rect r;
    int x;

    r = *rect;
    switch (mode) {
    case 0:
    case 3:
        x = (r.left + (r.right - font_StringWidth(text))) / 2;
        break;
    case 1:
        x = r.left + 4;
        break;
    case 2:
        x = r.right - font_StringWidth(text) - 4;
        break;
    }
    if (r.left > x)
        x = r.left;
    r.top = (r.bottom + (r.top - font_FontHeight())) / 2;
    font_PrintStr(x, r.top, text);
    if (mode == 3) {
        GBoxFill(lastStrPos.x, r.top, rect->right, r.top + fontHeight, _backColor);
        GBoxFill(rect->left, r.top, x, r.top + fontHeight, _backColor);
    }
}

void far win_SetColorNum(int color)
{
    colorEntry = win_colors[color];
    if ((displayType & 1) == 0)
        GSetAttrib(colorEntry[0] * 0x101, colorEntry[2] * 0x101, colorEntry[0] * 0x101);
    else
        GSetAttrib(colorEntry[0] * 0x101, colorEntry[3] * 0x101, colorEntry[0] * 0x101);
}

void far win_SetColorFromObj(char far *obj)
{
    if (obj[0x24] & OBJ_FLAG_SELECTED)
        colorEntry = win_colors[obj[0x27]];
    else
        colorEntry = win_colors[obj[0x26]];
    if ((displayType & 1) == 0)
        GSetAttrib(colorEntry[0] * 0x101, colorEntry[2] * 0x101, colorEntry[0] * 0x101);
    else
        GSetAttrib(colorEntry[0] * 0x101, colorEntry[3] * 0x101, colorEntry[0] * 0x101);
}

void far win_SetColorFromObjNum(int obj)
{
    win_LockWin(obj);
    win_SetColorFromObj(win_ObjAddr(obj));
    win_UnlockWin(obj);
}

void far win_RectFill(struct Rect far *rect)
{
    if (colorEntry[3] != colorEntry[2] && !(displayType & 1)) {
        GSetAttrib(colorEntry[3] * 0x101, colorEntry[2] * 0x101, colorEntry[0] * 0x101);
        if (ribbonBarHeight != 0)
            GPatBox(rect->left, rect->top, rect->right - 1, rect->bottom - 1, 0);
        else
            GPatBox(rect->left, rect->top, rect->right, rect->bottom, 0);
        GSetAttrib(colorEntry[0] * 0x101, colorEntry[2] * 0x101, colorEntry[0] * 0x101);
    } else {
        if (ribbonBarHeight != 0)
            GPatBox(rect->left, rect->top, rect->right - 1, rect->bottom - 1, colorEntry[2] * 0x101);
        else
            GPatBox(rect->left, rect->top, rect->right, rect->bottom, colorEntry[2] * 0x101);
    }
}

void far win_FillObjRect(int obj, int color)
{
    struct Rect r;

    win_GetObjRect(obj, &r);
    GRectFill(&r, color);
}

void far win_RectFillOutline(struct Rect far *rect, int width)
{
    win_RectFill(rect);
    GRectOutline(rect, width);
}

void far win_RectOutline(struct Rect far *rect, int width)
{
    GRectOutline(rect, width);
}

void far win_RectVOutline(struct Rect far *rect, int width)
{
    struct Sides sides;

    sides.left = 0;
    sides.right = 0;
    sides.top = 1;
    sides.bottom = 1;
    GRectPartialMixedOutline(rect, width, sides, _foreColor, _foreColor);
}

void far win_RectHOutline(struct Rect far *rect, int width)
{
    struct Sides sides;

    sides.left = 1;
    sides.right = 1;
    sides.top = 0;
    sides.bottom = 0;
    GRectPartialMixedOutline(rect, width, sides, _foreColor, _foreColor);
}

void win_DrawButtonBorder(void)
{
    WinPrintf("JunkRoutine: win_DrawButtonBorder\n");
}

void far win_DrawObjectI(struct Obj far *obj)
{
    char far * far *h;
    char far *text;
    char far *p;
    struct Rect far *rect;
    struct Rect outline;

    rect = (struct Rect far *)obj;
    win_SetColorFromObj((char far *)obj);
    if (obj->flags & OBJ_FLAG_CLIP_CONTENT) {
        clip_Push();
        clip_SubInclude((char far *)obj);
    }
    switch (obj->type) {
    case 2:
        win_RectFill(rect);
        break;
    case 7:
    case 8:
        WinPrintf("JunkObject: Slider\n");
        break;
    case 4:
        WinPrintf("JunkObject: List\n");
        break;
    case 5:
        GRectFill(rect, colorEntry[2] * 0x101);
        win_DrawButtonBorder();
        win_SetColorFromObj((char far *)obj);
    case 9:
    plainText:
        text = (char far *)obj + 0x2a; /* Inline List/text payload here; a common Obj payload member is unresolved. */
        goto drawText;
    case 6:
        win_DrawBitMapAtObj((struct Rect far *)obj, obj->payload28);
        break;
    case 12:
        WinPrintf("Title(%d)(%d)\n", rect->top, rect->bottom);
        break;
    case 13:
        win_DrawBitMapAtObj((struct Rect far *)obj, *(int far *)((char far *)&obj->palette + ((obj->flags & OBJ_FLAG_SELECTED) ? 2 : 4)));
        break;
    case 15:
        {
            outline = *rect;
            ++outline.right;
            ++outline.bottom;
            win_RectOutline(&outline, *(char far *)&obj->payload28);
        }
        break;
    case 17:
        GRectFill(rect, colorEntry[2] * 0x101);
        win_DrawButtonBorder();
        win_SetColorFromObj((char far *)obj);
    case 16:
        font_SetFont(*(char far *)&obj->payload28);
        if (obj->text_handle == 0) {
            text = (char far *)obj + 0x2e;
            if (win_RESEDFlag != 0 || strchr(text, '%') == 0) {
        drawText:
                font_SetFont(*(char far *)&obj->payload28);
                gr_JustifyStrInRect(rect, text, ((unsigned)obj->flags & OBJ_FLAG_JUSTIFY_MASK) >> 7);
            }
        } else {
            h = obj->text_handle;
            p = *h;
            gr_JustifyStrInRect(rect, p, ((unsigned)obj->flags & OBJ_FLAG_JUSTIFY_MASK) >> 7);
        }
        font_SetFont(0);
        break;
    case 19:
        win_RectHOutline(rect, *(char far *)&obj->payload28);
        break;
    case 20:
        win_RectVOutline(rect, *(char far *)&obj->payload28);
        break;
    case 21:
        win_RectFill(rect);
        win_RectHOutline(rect, *(char far *)&obj->payload28);
        break;
    case 22:
        win_RectFill(rect);
        win_RectVOutline(rect, *(char far *)&obj->payload28);
        break;
    }
    if (obj->flags & OBJ_FLAG_SELECTED) {
        switch (obj->type) {
        case 1:
        case 6:
            GRectInv((struct Rect far *)obj);
            break;
        }
    }
    if (obj->flags & OBJ_FLAG_CLIP_CONTENT)
        clip_Pop();
}

void far win_DrawObject(struct Obj far *obj)
{
    if (obj->flags & 1)
        win_DrawObjectI(obj);
}

void far win_DrawObjectNum(int objNum)
{
    win_LockWin(objNum);
    win_DrawObjectI((struct Obj far *)win_ObjAddr(objNum));
    win_UnlockWin(objNum);
}

void far win_DrawWinIcons(void)
{
}

void far win_DrawWindow(int win)
{
    char far *w;
    int n;
    int i;

    win_LockWinHigh(win);
    w = (char far *)win_handles[win >> 8];
    if ((((struct Win far *)w)->flags & 0x20) == 0) {
        if (win_drawHooks[win >> 8])
            (*win_drawHooks[win >> 8])(1);
        n = ((struct Win far *)w)->count;
        for (i = 1; i < n; i++) {
            if (!updateRgn || RectInRegion(updateRgn, &((struct Win far *)w)->objs[i]->rect))
                win_DrawObject((struct Obj far *)((struct Win far *)w)->objs[i]);
            if (i == 0)
                *(struct Rect far *)w = *(struct Rect far *)((struct Win far *)w)->objs[0];
        }
        if (win_drawHooks[win >> 8])
            (*win_drawHooks[win >> 8])(2);
    }
    win_UnlockWin(win);
}

void far win_DrawTitle(int win)
{
    char far *text = 0;
    struct Win far *w;
    struct Obj far *obj;
    char far * far *handle;
    int i;

    win_LockWin(win);
    w = win_handles[win >> 8];
    for (i = 0; i < w->count; i++) {
        obj = w->objs[i];
        switch (obj->type) {
        case 12:
            text = (char far *)obj + 0x2a;
            break;
        case 18:
            handle = obj->text_handle;
            if (handle)
                text = *handle;
            break;
        }
    }
    win_UnlockWin(win);
    if (text)
        SetWindowText(win_hwnd[win >> 8], text);
}

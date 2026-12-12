/* Geometry and evaluation of window-relative object coordinates. */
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

extern int far win_numOfWindows;
extern int far ribbonBarHeight;
extern int far font_StringWidth(char *);
extern int far font_FontHeight(void);
extern void far gr_BitMapSize(struct Pt *, int);
#define OBJ_FLAG_AUTO_SIZE 0x40

void far win_SortRect(struct Rect far *r)
{
    int t;

    t = r->left;
    if (t > r->right) {
        r->left = r->right;
        r->right = t;
    }
    t = r->top;
    if (t > r->bottom) {
        r->top = r->bottom;
        r->bottom = t;
    }
}

struct Pt far win_StringSize(char far *text)
{
    struct Pt size;

    size.x = font_StringWidth(text);
    size.y = font_FontHeight();
    return size;
}

struct Pt far win_AutoSize(char far *obj)
{
    static struct Pt size;
    char far *text;

    switch (obj[0x21]) {
    default:
        size.x = ((struct Rect far *)obj)->right - ((struct Rect far *)obj)->left;
        size.y = ((struct Rect far *)obj)->bottom - ((struct Rect far *)obj)->top;
        break;
    case 5:
    case 12:
        text = obj + 0x28;
        size = win_StringSize(text);
        size.x += 8;
        size.y += 8;
        break;
    case 6:
    case 13:
        gr_BitMapSize(&size, *(int far *)(obj + 0x28));
        break;
    case 9:
        text = obj + 0x28;
        size = win_StringSize(text);
        break;
    case 16:
    case 18:
        text = obj + 0x2c;
        size = win_StringSize(text);
        break;
    case 17:
        text = obj + 0x2c;
        size = win_StringSize(text);
        size.x += 8;
        size.y += 8;
        break;
    }
    return size;
}

int far win_GetVal(int obj, int kind)
{
    int win;
    int idx;
    int windowIndex;
    int value;
    char far *w;
    int far *r;

    win = obj & 0xff00;
    windowIndex = win >> 8;
    if (windowIndex < win_numOfWindows || win >= 0x2800) {
        win_LockWin(win);
        w = (char far *)win_handles[win >> 8];
        if (((struct Win far *)w)->count > (idx = obj & 0xff)) {
            r = (int far *)((struct Win far *)w)->objs[idx];
            win_UnlockWin(win);
            value = r[kind];
            return value;
        }
        win_UnlockWin(win);
    }
    return 0x8000;
}

int far win_GetArg(int win, int idx)
{
    int windowIndex;
    int result;

    windowIndex = win >> 8;
    if (win_numOfWindows <= windowIndex && win < 0x2800)
        return 0x8000;
    result = win_handles[win >> 8]->args[idx]; /* Window argument words at +10; their extent and common owning member remain unknown. */
    return result;
}

int far _win_CalcObjElement(char far *obj, int axis, int win)
{
    int v;
    int kind;
    int ref;
    int mode;

    mode = ((int far *)(obj + 0x18))[axis];
    switch (mode) {
    default:
        return 1;
    case 0:
        v = 0;
        break;
    case 1:
        kind = 0;
        goto get;
    case 2:
        kind = 1;
        goto get;
    case 3:
        kind = 2;
        goto get;
    case 4:
        kind = 3;
    get:
        ref = ((int far *)(obj + 0x10))[axis];
        v = win_GetVal(ref, kind);
        break;
    case 5:
        ref = ((int far *)(obj + 0x10))[axis];
        v = win_GetArg(win, ref);
        break;
    }
    if (v != (int)0x8000)
        return v + ((int far *)(obj + 8))[axis];
    return 0x8000;
}

/* Recalc uses the typed object fields and the signed high byte of the window ID. */
static int getWindowArgument(int win, int idx)
{
    signed char windowIndex;
    int result;

    windowIndex = win >> 8;
    if (win_numOfWindows <= windowIndex && win < 0x2800)
        return 0x8000;
    result = win_handles[win >> 8]->args[idx]; /* Window argument words at +10; their extent and common owning member remain unknown. */
    return result;
}

static int calcWindowElement(struct Obj far *obj, int axis, int win)
{
    int v;
    int kind;
    int ref;
    int mode;

    mode = obj->mode[axis];
    switch (mode) {
    default:
        return 1;
    case 0:
        v = 0;
        break;
    case 1:
        kind = 0;
        goto get;
    case 2:
        kind = 1;
        goto get;
    case 3:
        kind = 2;
        goto get;
    case 4:
        kind = 3;
    get:
        ref = obj->ref[axis];
        v = win_GetVal(ref, kind);
        break;
    case 5:
        ref = obj->ref[axis];
        v = getWindowArgument(win, ref);
        break;
    }
    if (v != (int)0x8000)
        return v + ((int far *)&obj->layout)[axis];
    return 0x8000;
}

void far win_Recalc(int win)
{
    struct Win far *w;
    int n;
    int i;
    int changed;
    int unresolved;
    struct Obj far *obj;
    struct Pt size;
    int far *p;
    int k;
    int v;
    struct Rect far *r;

    w = win_handles[win >> 8];
    n = w->count;
    for (i = 0; i < n; i++) {
        r = (struct Rect far *)w->objs[i];
        r->left = r->right = r->top = r->bottom = 0x8000;
    }
    changed = 1;
    while (changed) {
        unresolved = 0;
        changed = 0;
        for (i = 0; i < n; i++) {
            obj = w->objs[i];
            if (obj->flags & OBJ_FLAG_AUTO_SIZE) {
                size = win_AutoSize((char far *)obj);
                ((int far *)obj)[6] = size.x;
                ((int far *)obj)[7] = size.y;
            }
            p = (int far *)obj;
            for (k = 0; k < 4; k++, p++) {
                v = calcWindowElement(obj, k, win);
                if (*p != v) {
                    *p = v;
                    changed++;
                }
                if (v == (int)0x8000)
                    unresolved++;
            }
        }
    }
    w->rect = w->objs[0]->rect;
    if (w->objs[0]->type == 15) {
        int width;
        obj = w->objs[0];
        width = *(char far *)&obj->payload28;
        w->rect.left += width;
        w->rect.top += width;
        w->rect.right -= width + 1;
        w->rect.bottom -= width + 1;
    }
    for (i = 0; i < n; i++) {
        obj = w->objs[i];
        win_SortRect(&obj->rect);
        if (ribbonBarHeight) {
            obj->rect.left -= w->rect.left + 2;
            obj->rect.right -= w->rect.left + 2;
        } else {
            obj->rect.left -= w->rect.left;
            obj->rect.right -= w->rect.left;
        }
        if (w->flags & 4) {
            obj->rect.top -= w->rect.top + 18;
            obj->rect.bottom -= w->rect.top + 18;
        } else if (ribbonBarHeight) {
            obj->rect.top -= w->rect.top + 2;
            obj->rect.bottom -= w->rect.top + 2;
        } else {
            obj->rect.top -= w->rect.top;
            obj->rect.bottom -= w->rect.top;
        }
        --obj->rect.right;
        --obj->rect.bottom;
    }
    if (w->objs[0]->type == 15)
        w->objs[0]->rect.top = 0;
}

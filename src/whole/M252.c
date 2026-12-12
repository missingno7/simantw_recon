/* Window resources, message dispatch and proximity menus. */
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

struct Event { long time, message; struct Pt mouse; int code, modifiers; };
struct MSG {
    int hwnd;
    unsigned message, wParam;
    long lParam;
    unsigned long time;
    struct Pt pt;
};
typedef void (far *Hook)(int);
extern Hook far win_drawHooks[];
extern struct Rect far win_offsets[];
extern int far win_numOfWindows, win_numOfColors, win_numOfGroups;
extern char far win_colors[][6];
extern int far activeAppFlag;
extern struct Pt far lastStrPos;
extern int near rootWnd;
extern int near hInst;
extern int near clipDC;
extern int near paletteH;
extern char near displayType;
struct Color { unsigned char r, g, b, flags; };
extern struct Color __based(__segname("SIMANT_DATA_GROUP")) rgb[16];
extern struct Color far egargb[16];
extern void far InitPalette(void);
extern void far font_InitFonts(void);
extern void far font_SetFont(int);
extern void far win_LockInit(void);
extern void far win_Recalc(int);
extern void far win_SetColorFromObjNum(int);
extern void far win_RectFill(struct Rect far *);
extern void far GBoxFill(int,int,int,int,int);
extern void far gr_CenterStrInRectClear(struct Rect far *, char far *);
extern unsigned far db_LoadObject(int,int,int);
extern void far db_ReleaseObject(int,int);
extern void far db_PurgeObject(int,int);
extern void far db_UnhookObject(int,int);
extern void far *mem_Lock(unsigned);
extern int far mem_Unlock(unsigned);
extern void *memset(void *,int,unsigned);
extern void *_fmemcpy(void *,const void *,unsigned);
extern char *strchr(const char *,int);
extern unsigned strlen(const char *);
extern char *strcpy(char *,const char *);
extern int vsprintf(char *,char *,char *);
extern char far * far *Ralloc(long,int,char *);
extern char far * far *RallocRealloc(char far * far *,long,int);
extern void far clip_Off(void);
extern void far clip_Push(void);
extern void far clip_Pop(void);
extern void far MSClipStart(int);
extern void far MSClipEnd(void);
extern int far MyGetCapture(void);
extern int far MySetCapture(int);
extern void far MyReleaseCapture(void);
extern void far ButtonHeldInit(void);
extern int far ButtonHeld(void);
extern long far PaintStuff(unsigned,unsigned,unsigned,long,long);

extern int far pascal GetTopWindow(int);
extern int far pascal IsWindowVisible(int);
extern int far pascal GetNextWindow(int,int);
extern int far pascal GetWindow(int,int);
extern int far pascal GetProp(int,char *);
extern int far pascal SetProp(int,char *,int);
extern int far pascal GetDesktopWindow(void);
extern int far pascal GetClientRect(int,struct Rect *);
extern int far pascal ClientToScreen(int,struct Pt *);
extern int far pascal ScreenToClient(int,struct Pt *);
extern int far pascal GetWindowRect(int,struct Rect *);
extern int far pascal IntersectRect(struct Rect *,struct Rect *,struct Rect *);
extern int far pascal EqualRect(struct Rect *,struct Rect *);
extern int far pascal IsZoomed(int);
extern int far pascal ShowWindow(int,int);
extern int far pascal DeleteObject(int);
extern int far pascal GetSystemMetrics(int);
extern int far pascal BringWindowToTop(int);
extern int far pascal SetWindowPos(int,int,int,int,int,int,int);
extern int far pascal InvalidateRect(int,struct Rect *,int);
extern int far pascal UpdateWindow(int);
extern int far pascal GetSystemMenu(int,int);
extern int far pascal GetMenuItemCount(int);
extern int far pascal RemoveMenu(int,int,int);
extern int far pascal InsertMenu(int,int,int,int,char *);
extern int far pascal AppendMenu(int,int,int,char *);
extern int far pascal CreateWindow(char *,char *,unsigned long,int,int,int,int,int,int,int,void *);
extern int far pascal PeekMessage(struct MSG *,unsigned,unsigned,unsigned,unsigned);
extern int far pascal TranslateMessage(struct MSG *);
extern long far pascal DispatchMessage(struct MSG *);
extern long far pascal SendMessage(int,unsigned,unsigned,long);
extern int far pascal GetCursorPos(struct Pt *);
extern int far pascal LSTRLEN(char *);
extern char * far pascal LSTRCPY(char *,char *);
extern int far pascal SaveDC(int);
extern int far pascal IntersectClipRect(int,int,int,int,int);
extern int far pascal RestoreDC(int,int);
extern unsigned far pascal SetCapture(unsigned);
extern void far pascal ReleaseCapture(void);
extern void far pascal EndDialog(unsigned,int);

extern int near win_hwnd[45];
extern int near ribbonBarHeight;
#define HWND_OF(id) win_hwnd[(id) >> 8]
#define WIN(id) win_handles[(id) >> 8]
#define WM_PAINT 0x0f
#define WM_INITDIALOG 0x110
#define WM_LBUTTONDOWN 0x201

int far MyGetTopWindow(int window)
{
    register int topWindow;

    topWindow = GetTopWindow(window);
    if (topWindow == 0)
        return 0;
    do {
        if (IsWindowVisible(topWindow))
            break;
        topWindow = GetNextWindow(topWindow, 2);
    } while (topWindow != 0);

    if (topWindow && GetWindow(topWindow, 4))
        topWindow = GetWindow(topWindow, 4);
    return topWindow;
}

int far win_IsWinExposed(int object)
{
    struct Rect client;
    struct Pt point;
    struct Rect root;
    struct Rect overlap;

    GetClientRect(win_hwnd[object >> 8], &client);
    point.x = client.left;
    point.y = client.top;
    ClientToScreen(win_hwnd[object >> 8], &point);
    client.left = point.x;
    client.top = point.y;
    point.x = client.right;
    point.y = client.bottom;
    ClientToScreen(win_hwnd[object >> 8], &point);
    client.right = point.x;
    client.bottom = point.y;
    GetWindowRect(rootWnd, &root);
    IntersectRect(&overlap, &client, &root);
    return EqualRect(&overlap, &client);
}

int far win_IsWinInFront(int window)
{
    int hwnd;

    hwnd = MyGetTopWindow(rootWnd);

    if (hwnd && GetProp(hwnd, "INDEX") == window)
        return 1;
    return 0;
}

void far win_FlushEvents(void)
{
    struct MSG message;

    while (PeekMessage(&message, 0, 0x200, 0x209, 1) ||
           PeekMessage(&message, 0, 0x100, 0x108, 1) ||
           PeekMessage(&message, 0, 0x21, 0x21, 1)) {
    }
}

int far win_IsWinOpen(int win)
{
    if (HWND_OF(win) && IsWindowVisible(HWND_OF(win)))
        return 1;
    return 0;
}

int far win_IsWinZoomed(int win)
{
    if (HWND_OF(win) && IsZoomed(HWND_OF(win)))
        return 1;
    return 0;
}

void win_Zoom(int window)
{
    ShowWindow(win_hwnd[window >> 8], 3);
}

void far win_GetObjRect(int obj, struct Rect far *rect)
{
    struct Win far *w;

    win_LockWin(obj);
    w = WIN(obj);
    *rect = w->objs[obj & 0xff]->rect;
    if (ribbonBarHeight) {
        ++rect->right;
        ++rect->bottom;
    }
    win_UnlockWin(obj);
}

char far * far win_ObjAddr(int obj)
{
    struct Win far *w = WIN(obj);
    if (w->count <= (obj & 0xff))
        Punt("Attempt to get obj address outsize window");
    return (char far *)w->objs[obj & 0xff];
}

char far * far win_WinObjAddr(int win, int obj)
{
    return win_ObjAddr((win & 0xff00) + obj);
}

char far *win_WinAddr(int win)
{
    return (char far *)WIN(win);
}

int far win_SetPalette(int id)
{
    unsigned h;
    char far *p;
    unsigned char far *q;
    int j;
    unsigned long best, distance;
    int i;
    char pal[18];

    h = db_LoadObject(id, 0xf, 0);
    if (h == 0)
        return 0;
    p = mem_Lock(h);
    switch (p[1]) {
    case 0:
        if (displayType == 0) {
            q = (unsigned char far *)p + 2;
            for (i = 0; i < 16; q += 3, i++)
                pal[i] = ((((q[0] & 0x10) | ((((q[1] & 0x10) | ((q[2] & 0x10) >> 1)) >> 1) | (q[2] & 0x20))) >> 1 | (q[1] & 0x20)) >> 1) | (q[0] & 0x20);
        } else if (displayType == 8) {
            q = (unsigned char far *)p + 2;
#define SQUARE(x) ((unsigned)(x) * (unsigned)(x))
#define DISTANCE(k) (SQUARE(rgb[k].r - q[0]) + SQUARE(rgb[k].g - q[1]) + SQUARE(rgb[k].b - q[2]))
            for (i = 0; i < 16; i++, q += 3) {
                best = DISTANCE(0);
                for (j = 1; j < 16; j++) {
                    distance = DISTANCE(j);
                    if (distance < best)
                        best = distance;
                }
            }
#undef DISTANCE
#undef SQUARE
            q = (unsigned char far *)p + 2;
            for (i = 0; i < 16; i++, q += 3) {
                egargb[i].r = rgb[i].r = q[0];
                egargb[i].g = rgb[i].g = q[1];
                egargb[i].b = rgb[i].b = q[2];
            }
            if (paletteH) {
                DeleteObject(paletteH);
                paletteH = 0;
            }
            InitPalette();
        }
        break;
    }
    mem_Unlock(h);
    db_ReleaseObject(id, 0xf);
    return 1;
}

void far RepointObjects(int win)
{
    char far *w;
    int n;
    int i;
    char far *p;

    w = (char far *)WIN(win);
    n = ((struct Win far *)w)->count;
    p = w + n * 4 + 0x2c;
    for (i = 0; i < n; i++) {
        ((struct Win far *)w)->objs[i] = (struct Obj far *)p;
        p += *(int far *)(p + 0x22);
    }
}

void far win_LoadWindow(int win)
{
    unsigned h;
    char far *obj;
    int i;
    char far *w;

    h = db_LoadObject(win >> 8, 0, 1);
    if (h == 0)
        Punt("CANNOT LOAD WINDOW %03x", win);
    w = (char far *)(WIN(win) = mem_Lock(h));
    win_LockWin(win);
    RepointObjects(win);
    obj = ((char far * far *)(w + 0x2c))[0];
    if (win_offsets[win >> 8].left != (int)0x8000)
        *(struct Rect far *)(obj + 8) = win_offsets[win >> 8];
    else
        win_offsets[win >> 8] = *(struct Rect far *)(obj + 8);
    ((struct Win far *)w)->flags &= ~0x800;
    for (i = 0; i < *(int far *)(w + 0xc); i++) {
        obj = ((char far * far *)(w + 0x2c))[i];
        if (i == 0)
            *(struct Rect far *)w = *(struct Rect far *)obj;
        switch (obj[0x21]) {
        case 4:
            memset(obj + 0x2a, 0, 14);
            break;
        case 16:
        case 17:
        case 18:
            *(char far * far *)(obj + 0x2a) = 0;
            break;
        }
    }
    win_UnlockWin(win);
}

static struct Rect initialOffset = { -32768, -32768, -32768, -32768 };

int far win_LoadAllWindows(void)
{
    struct Rect rect;
    unsigned handle;
    void far *p;
    int far *src;
    int far *dst;
    unsigned n;
    char far *bsrc;
    char far *bdst;
    int i;

    GetWindowRect(GetDesktopWindow(), &rect);
    font_InitFonts();
    win_LockInit();

    memset((void far *)win_drawHooks, 0, 0xb4);

    for (i = 0; i < 45; i++)
        win_offsets[i] = initialOffset;

    switch (displayType - 9) {
    case 0:
        if (rect.bottom > 0x1e0)
            handle = db_LoadObject(7, 9, 0);
        else
            handle = db_LoadObject(5, 9, 0);
        break;
    case 1:
        if (rect.bottom > 0x1e0)
            handle = db_LoadObject(8, 9, 0);
        else
            handle = db_LoadObject(0, 9, 0);
        break;
    default:
        handle = db_LoadObject(displayType, 9, 0);
        break;
    }
    if (handle != 0) {
        _fmemcpy((void far *)win_offsets, mem_Lock(handle), 0x140);
        mem_Unlock(handle);

        switch (displayType - 9) {
        case 0:
            if (rect.bottom > 0x1e0)
                db_PurgeObject(7, 9);
            else
                db_PurgeObject(5, 9);
            break;
        case 1:
            if (rect.bottom > 0x1e0)
                db_PurgeObject(8, 9);
            else
                db_PurgeObject(0, 9);
            break;
        default:
            db_PurgeObject(displayType, 9);
            break;
        }
    }

    handle = db_LoadObject(0x80, 0, 0);
    if (handle == 0) {
        Punt("Cannot load resource\nplease try another");
    } else {
        p = mem_Lock(handle);
        src = (int far *)p;
        win_numOfWindows = src[0];
        win_numOfColors = src[1];
        win_numOfGroups = src[2];
        mem_Unlock(handle);
        db_PurgeObject(0x80, 0);
    }

    handle = db_LoadObject(0x81, 0, 0);
    p = mem_Lock(handle);
    bsrc = (char far *)p;
    bdst = (char far *)win_colors;
    n = win_numOfColors * 6;
    _fmemcpy(bdst, bsrc, n);
    mem_Unlock(handle);
    db_PurgeObject(0x81, 0);

    for (i = 0; i < win_numOfWindows; i++) {
        win_LoadWindow(i << 8);
        db_UnhookObject(i, 0);
        win_hwnd[i] = 0;
    }
    return 1;
}

void far win_Open(int win, ...)
{
    struct Win far *window;
    struct Obj far *obj;
    char far * far *record;
    char far *text, *caption;
    unsigned long style;
    int dy, dx, ribbon;
    int menu, i;

    style = 0;
    ribbon = dy = dx = 0;
    win_LockWinHigh(win);
    window = WIN(win);
    window->args[0] = (&win)[1];
    window->args[1] = (&win)[2];
    window->args[2] = (&win)[3];
    window->args[3] = (&win)[4];
    win_Recalc(win);
    window = WIN(win);

    window->flags |= 0x200;
    if (window->objs[0]->mode[0] != 5)
        ribbon = ribbonBarHeight;
    if (window->flags & 4) {
        style = 0x00c80000L;
        dy = GetSystemMetrics(4) - 18;
        if (ribbonBarHeight) {
            dy -= 2;
            dx -= 4;
        }
    } else if (ribbonBarHeight) {
        dy = dx = -4;
    }
    if (window->flags & 8) {
        style |= 0x00340000L;
        dx += 2 * GetSystemMetrics(32) + GetSystemMetrics(2);
        dy += 2 * GetSystemMetrics(33) + GetSystemMetrics(3);
    } else if (window->flags & 4) {
        style |= 0x00800000L;
        dx += 2 * GetSystemMetrics(5);
        dy += 2 * GetSystemMetrics(6);
    } else {
        style |= 0x00400000L;
        dx += 2 * (GetSystemMetrics(5) + GetSystemMetrics(7));
        dy += 2 * (GetSystemMetrics(6) + GetSystemMetrics(8));
    }
    if (HWND_OF(win)) {
        if (IsWindowVisible(HWND_OF(win))) {
            BringWindowToTop(HWND_OF(win));
            goto done;
        }
#define FIXED_AXIS(i) (!window->objs[0]->mode[i] || window->objs[0]->ref[i] == win)
        if (window->objs[0]->mode[0] != 5 && FIXED_AXIS(0) && FIXED_AXIS(1) &&
            FIXED_AXIS(2) && FIXED_AXIS(3)) {
            BringWindowToTop(HWND_OF(win));
            if (IsZoomed(HWND_OF(win)))
                ShowWindow(HWND_OF(win), 3);
            else
                ShowWindow(HWND_OF(win), 1);
        } else {
            SetWindowPos(HWND_OF(win), 0, window->rect.left, window->rect.top - ribbon,
                         window->rect.right - window->rect.left + dx,
                         window->rect.bottom - window->rect.top + dy, 0x20);
            BringWindowToTop(HWND_OF(win));
            ShowWindow(HWND_OF(win), 1);
        }
#undef FIXED_AXIS
        UpdateWindow(HWND_OF(win));
    } else {
        if (window->flags & 0x10)
            style |= 0x00ca0000L;
        if (window->flags & 0x80)
            style |= 0x01000000L;
        if (window->flags & 0x100)
            style |= 0x00c90000L;
        style |= 0x44000000L;
        record = 0;
        text = 0;
        for (i = 0; i < window->count; i++) {
            obj = window->objs[i];
            switch (obj->type) {
            case 12:
                text = (char far *)obj + 0x2a;
                style |= 0xc00000L;
                break;
            case 18:
                record = obj->text_handle;
                if (!record) {
                    text = obj->format;
                    if (strchr(text, '%'))
                        text = 0;
                }
                style |= 0xc00000L;
                break;
            }
        }
        if (record)
            text = *record;
        caption = text ? text : "Generic Window";
        HWND_OF(win) = CreateWindow("GenericWindow", caption, style,
                         window->rect.left, window->rect.top - ribbon,
                         window->rect.right - window->rect.left + dx,
                         window->rect.bottom - window->rect.top + dy, rootWnd, 0, hInst, 0);
        SetProp(HWND_OF(win), "INDEX", win);
        if (style & 0x80000L) {
            menu = GetSystemMenu(HWND_OF(win), 0);
            RemoveMenu(menu, GetMenuItemCount(menu) - 3, 0x400);
            InsertMenu(menu, GetMenuItemCount(menu) - 2, 0x400, 0xf060, "&Close\tCtrl+F4");
            RemoveMenu(menu, 0xf130, 0);
            RemoveMenu(menu, GetMenuItemCount(menu) - 1, 0x400);
            AppendMenu(menu, 0x800, 0, 0);
            AppendMenu(menu, 0, 0xf040, "Nex&t\tCtrl+F6");
        }
        BringWindowToTop(HWND_OF(win));
        ShowWindow(HWND_OF(win), 5);
        InvalidateRect(HWND_OF(win), 0, 1);
        UpdateWindow(HWND_OF(win));
    }
done:
    clip_Off();
    win_UnlockWin(win);
    win_FlushEvents();
}

void far win_Close(int win)
{
    int top;

    if (HWND_OF(win)) {
        WIN(win)->flags &= ~0x200;
        ShowWindow(HWND_OF(win), 0);
        top = MyGetTopWindow(rootWnd);
        if (top) {
            BringWindowToTop(top);
            SendMessage(top, 0x86, activeAppFlag, 0L);
        }
    }
}

int far win_Events(void)
{
    struct MSG msg;
    int acted;

    acted = 0;
    while (PeekMessage(&msg, 0, 0, 0, 1)) {
        if (msg.message == 0x201 || msg.message == 0x202)
            acted = 1;
        if (msg.message == 0x100 && (msg.wParam == 0x20 || msg.wParam == 0x2d))
            acted = 1;
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return acted;
}

int far win_FindObject(int win, struct Pt far *point)
{
    struct Win far *w;
    struct Obj far *obj;
    int i;

    w = WIN(win);
    for (i = w->count - 1; i >= 0; i--) {
        obj = w->objs[i];
        if ((obj->flags & 2) && PointInRect(point, &obj->rect))
            return win | i;
    }
    return win;
}

void UpdateAllWindows(void)
{
    struct MSG message;

    if (PeekMessage(&message, 0, 0x0f, 0x0f, 1)) {
        do {
            UpdateWindow(message.hwnd);
        } while (PeekMessage(&message, 0, 0x0f, 0x0f, 1));
    }
}

int far win_GetEvent(struct Event far *ev)
{
    int event, hwnd, win, object;
    struct MSG msg;

    event = 0;
    while (PeekMessage(&msg, 0, 0, 0, 1) && !event) {
        if (msg.message == 0x201 || msg.message == 0x202)
            event = 1;
        if (msg.message == 0x100 && (msg.wParam == 0x20 || msg.wParam == 0x2d))
            event = 1;
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    if (event) {
        hwnd = MyGetCapture();
        ev->code = 0;
        if (!hwnd)
            hwnd = MyGetTopWindow(rootWnd);
        if (hwnd && (win = GetProp(hwnd, "INDEX")) > 0) {
            GetCursorPos(&ev->mouse);
            ScreenToClient(hwnd, &ev->mouse);
            object = win_FindObject(win, &ev->mouse);
            ev->code = object;
            if (!object)
                ev->code = (win >> 8) | 0xff00;
        }
    }
    return event;
}

void far win_SetObjFormatStr(int obj, ...)
{
    char far *o;
    char buf[100];
    int len;
    char far * far *rec;

    win_LockWin(obj);
    vsprintf(buf, (o = win_ObjAddr(obj)) + 0x2e, (char far *)(&obj + 1));
    len = LSTRLEN(buf) + 1;
    if ((rec = ((struct Obj far *)o)->text_handle) != 0) {
        if (LSTRLEN(*rec) + 1 < len) {
            rec = RallocRealloc(rec, (long)(len + 4), 1);
            ((struct Obj far *)o)->text_handle = rec;
        }
    } else {
        rec = Ralloc((long)(len + 8), 1, "formatStr");
        ((struct Obj far *)o)->text_handle = rec;
    }
    LSTRCPY(*rec, buf);
    win_UnlockWin(obj);
}

void win_ToTop(int window)
{
    BringWindowToTop(win_hwnd[window >> 8]);
}

void far win_Swap(int from, int to, ...)
{
    char far *w, *dest;
    struct Rect origin;
    struct Rect rect;
    char far *obj;

    if (!HWND_OF(from))
        return;
    win_LockWin(from);
    w = (char far *)WIN(from);
    origin = *(struct Rect far *)(((char far * far *)(w + 0x2c))[0] + 8);
    rect = *(struct Rect far *)w;
    ((struct Win far *)w)->flags &= ~0x200;
    win_UnlockWin(from);
    win_LockWin(to);
    dest = (char far *)WIN(to);
    obj = ((char far * far *)(dest + 0x2c))[0];
    *(int far *)(obj + 8) = origin.left;
    *(int far *)(obj + 0xa) = origin.top;
    *(struct Rect far *)dest = rect;
    *(struct Rect far *)obj = *(struct Rect far *)dest;
    ((int far *)(dest + 0x10))[0] = (&to)[2];
    ((int far *)(dest + 0x10))[1] = (&to)[3];
    ((int far *)(dest + 0x10))[2] = (&to)[4];
    ((int far *)(dest + 0x10))[3] = (&to)[5];
    win_Recalc(to);
    ((struct Win far *)dest)->flags |= 0x200;
    win_UnlockWin(to);
    SetProp(HWND_OF(from), "INDEX", to);
    HWND_OF(to) = HWND_OF(from);
    HWND_OF(from) = 0;
    ShowWindow(HWND_OF(to), 5);
    InvalidateRect(HWND_OF(to), 0, 1);
}

void far win_SetWinDrawHook(int win, Hook hook)
{
    win_drawHooks[win >> 8] = hook;
}

void far win_SetObjBitmap(int obj, int bitmap)
{
    char far *o;

    win_LockWin(obj);
    o = win_ObjAddr(obj);
    if (((struct Obj far *)o)->type != 6)
        Punt("Attempt to set bitmap on non-bitmap object");
    ((struct Obj far *)o)->payload28 = bitmap;
    win_UnlockWin(obj);
}

void far win_CenterStrAtObj(int obj, char far *text)
{
    struct Rect r;

    win_SetColorFromObjNum(obj);
    win_GetObjRect(obj, &r);
    SaveDC(clipDC);
    IntersectClipRect(clipDC, r.left, r.top, r.right, r.bottom);
    gr_CenterStrInRectClear(&r, text);
    RestoreDC(clipDC, -1);
}

void far win_PrintfAtObj(int obj, char far *format, ...)
{
    char buf[100];

    vsprintf(buf, format, (char far *)(&format + 1));
    win_CenterStrAtObj(obj, buf);
}

void far win_ClearObjToEOL(int obj)
{
    struct Rect r;
    int c;
    int top;
    int left;

    win_LockWin(obj);
    win_GetObjRect(obj, &r);
    c = ((struct Obj far *)win_ObjAddr(obj))->palette;
    if (displayType & 1)
        c = win_colors[c][3];
    else
        c = win_colors[c][2];
    c = (c << 8) | (c & 0xff);
    top = lastStrPos.y;
    if (top < r.top)
        top = r.top;
    if (r.bottom > top) {
        if ((left = lastStrPos.x) < r.left) {
            win_UnlockWin(obj);
            return;
        }
        if (r.right > left) {
            GBoxFill(left, top, r.right, r.bottom, c);
        } else {
            win_UnlockWin(obj);
            return;
        }
    }
    win_UnlockWin(obj);
}

void far win_ObjFormatPrint(int obj, ...)
{
    char far *o;
    char buf[100];
    int len;
    char far * far *rec;

    win_LockWin(obj);
    o = win_ObjAddr(obj);
    if (((struct Obj far *)o)->flags & 1) {
        vsprintf(buf, o + 0x2e, (char far *)(&obj + 1));
        vsprintf(buf, o + 0x2e, (char far *)(&obj + 1));
        len = strlen(buf) + 1;
        if ((rec = ((struct Obj far *)o)->text_handle) != 0) {
            if ((int)strlen(*rec) + 2 < len) {
                rec = RallocRealloc(rec, (long)(len + 4), 1);
                ((struct Obj far *)o)->text_handle = rec;
            }
        } else {
            rec = Ralloc((long)(len + 8), 1, "formatStr");
            ((struct Obj far *)o)->text_handle = rec;
        }
        strcpy(*rec, buf);
        font_SetFont(o[0x28]);
        win_CenterStrAtObj(obj, buf);
        font_SetFont(0);
    }
    win_UnlockWin(obj);
}

void far win_DrawHBar(int obj, long fraction)
{
    struct Rect r;
    int right;

    win_SetColorFromObjNum(obj);
    win_GetObjRect(obj, &r);
    {
        int end = r.right;
        long extent = (long)(end - r.left);
        right = end;
        r.right = r.left + (int)((extent * fraction) / 65536L);
    }
    if (r.right > r.left)
        GRectFill(&r, _foreColor);
    if (r.right < right) {
        r.left = r.right;
        r.right = right;
        GRectFill(&r, _backColor);
    }
}

void far win_DrawVBar(int obj, long fraction)
{
    struct Rect r;
    int top;

    win_SetColorFromObjNum(obj);
    win_GetObjRect(obj, &r);
    {
        int end = r.bottom;
        int start = r.top;
        int height = end - start;
        top = start;
        r.top = end - (int)(((long)height * fraction) / 65536L);
    }
    if (r.top < r.bottom)
        GRectFill(&r, _foreColor);
    if (r.top > top) {
        r.bottom = r.top;
        r.top = top;
        GRectFill(&r, _backColor);
    }
}

void far win_GetObjSize(int obj, struct Pt far *size)
{
    char far *w;
    struct Rect r;

    win_LockWin(obj);
    w = (char far *)WIN(obj);
    r = *((struct Rect far * far *)(w + 0x2c))[obj & 0xff];
    size->x = r.right - r.left;
    size->y = r.bottom - r.top;
    win_UnlockWin(obj);
}

void far win_ObjInv(int obj)
{
    win_LockWin(obj);
    GRectInv(WIN(obj)->objs[obj & 0xff]);
    win_UnlockWin(obj);
}

unsigned int near lastProxObj = -1;
static int near dlgObject;

unsigned win_GetProxEvent(void)
{
    return lastProxObj;
}

void far _win_SetProxItem(int obj)
{
    clip_Push();
    MSClipStart(HWND_OF(obj));
    if (lastProxObj != -1 && (lastProxObj & 0xff))
        win_ObjInv(lastProxObj);
    if (obj != -1 && (obj & 0xff))
        win_ObjInv(obj);
    MSClipEnd();
    lastProxObj = obj;
    clip_Pop();
}

long far pascal _export IndirectDlgProc(unsigned hwnd, unsigned msg, unsigned wParam, long lParam)
{
    switch (msg) {
    case WM_PAINT:
        return PaintStuff(hwnd, msg, wParam, lParam, 0L);
    case WM_INITDIALOG:
        dlgObject = (int)lParam;
        win_hwnd[(int)lParam >> 8] = hwnd;
        SetProp(hwnd, "INDEX", (int)lParam);
        SetCapture(hwnd);
        break;
    case WM_LBUTTONDOWN:
        win_hwnd[dlgObject >> 8] = 0;
        ReleaseCapture();
        EndDialog(hwnd, 0);
        break;
    }
    return 0L;
}

int far win_DoProxMenu(int win, int item, ...)
{
    int result;
    struct Event ev;
    struct Pt pt;
    struct Rect root, rect;

    result = -1;
    pt.x = (&item)[1];
    pt.y = (&item)[2];
    if (item == -2) {
        item = -1;
    } else {
        GetWindowRect(rootWnd, &root);
        win_GetObjRect(win, &rect);
        ClientToScreen(MyGetTopWindow(rootWnd), &pt);
        if (rect.bottom - rect.top + pt.y > root.bottom) {
            pt.y += rect.top - rect.bottom;
            if (pt.y < root.top)
                pt.y = root.top;
        }
        if (rect.right - rect.left + pt.x > root.right) {
            pt.x += rect.left - rect.right;
            if (pt.x < root.left)
                pt.x = root.left;
        }
        ScreenToClient(rootWnd, &pt);
    }
    win_Open(win, pt.x, pt.y);
    MySetCapture(HWND_OF(win));
    if (item == -1)
        _win_SetProxItem(win);
    else
        _win_SetProxItem(win + item + 2);
    ButtonHeldInit();
    for (;;) {
        if (!win_IsWinOpen(win))
            goto closeMenu;
        if (!ButtonHeld())
            ev.code = win_GetProxEvent();
        else if (!win_GetEvent(&ev))
            continue;
        if ((unsigned)ev.code < (unsigned)win || (unsigned)win + 0x100 <= (unsigned)ev.code)
            continue;
        if ((unsigned)win + 2 <= (unsigned)ev.code)
            result = ev.code - win - 2;
        break;
    }
closeMenu:
    MyReleaseCapture();
    win_Close(win);
    lastProxObj = -1;
    return result;
}

void far win_InvalidateObject(int obj)
{
    struct Rect rect;
    win_GetObjRect(obj, &rect);
    InvalidateRect(HWND_OF(obj), &rect, 0);
}

int far win_IsPointInObj(struct Pt far *point, int obj)
{
    struct Rect rect;
    win_GetObjRect(obj, &rect);
    return PointInRect(point, &rect);
}

void far win_ClearObjArea(int obj)
{
    struct Rect rect;
    win_GetObjRect(obj, &rect);
    win_SetColorFromObjNum(obj);
    win_RectFill(&rect);
}

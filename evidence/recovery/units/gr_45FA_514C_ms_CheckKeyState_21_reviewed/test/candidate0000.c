typedef unsigned Handle;
typedef char far * far *StrList;
typedef struct Point { int x, y; } Point;
struct Rect { int left, top, right, bottom; };
extern int far pascal GetAsyncKeyState(unsigned);
extern int far pascal SwapMouseButton(int);
extern unsigned long far pascal GetTickCount(void);
extern long far TickCount(void);
extern void far DoFastBitmap(Point, int, int, void far *, int);
extern Handle far db_LoadObject(int, int, int);
extern void far db_ReleaseObject(int, int);
extern void far db_UnhookObject(int, int);
extern void far *mem_Lock(Handle);
extern int far mem_Unlock(Handle);
extern void far *mem_malloc(unsigned, char far *);
extern void far mem_free(void far *);
extern void far UnpackInit(char far *, int);
extern unsigned far Unpack(char far *, unsigned);
extern void far WinPrintf(char far *, ...);
extern void far *memcpy(void far *, const void far *, unsigned);
extern int far font_StringWidth(char far *);
extern int far font_FontHeight(void);
extern void far font_PrintStr(int, int, char far *);
extern void far GBoxFill(int, int, int, int, int);
extern int near _backColor;
extern int far ribbonBarHeight;
extern int far pascal GetCursorPos(void far *);
extern void far win_FlushEvents(void);
extern unsigned char near displayType;
extern int far pascal CheckMenuItem(unsigned, unsigned, unsigned);
extern int far pascal ModifyMenu(unsigned, unsigned, unsigned, unsigned, char far *);
extern int far pascal CreateMenu(void);
extern int far pascal CreatePopupMenu(void);
extern int far pascal AppendMenu(int, unsigned, unsigned, char far *);
extern int far pascal SetMenu(int, int);
extern char far * far strchr(char far *, int);
extern int far atoi(char far *);
extern int near mainRootWnd;
extern int near rootWnd;
extern int far MyGetTopWindow(int);
extern int far popUpMenuId;
extern int far pascal ClientToScreen(int, Point far *);
extern int far pascal TrackPopupMenu(int, unsigned, int, int, int, int, void far *);
extern int far pascal DestroyMenu(int);

int ms_CheckKeyState(unsigned int key)
{
    return GetAsyncKeyState(key) & 0x8000;
}

void far gr_FastMaskTileNoMask(int x, int y, void far *bits)
{
    Point p = { x, y };
    DoFastBitmap(p, 16, 16, bits, 0);
}

void ms_Delay(int delay)
{
    unsigned long deadline;

    deadline = GetTickCount() + delay;
    while (GetTickCount() < deadline)
        ;
}

int far gr_BitMapSize(Point far *size, int object)
{
    Handle h;
    int far *p;
    int hdr[6];

    h = db_LoadObject(object, 2, 1);
    if (h == 0) {
        size->x = size->y = 1;
        return 0;
    }
    p = (int far *)mem_Lock(h);
    if (p[0] == -1) {
        UnpackInit((char far *)(p + 2), p[1]);
        Unpack((char far *)hdr, 12);
        size->x = hdr[4];
        size->y = hdr[5];
    } else {
        size->x = p[4];
        size->y = p[5];
    }
    mem_Unlock(h);
    db_ReleaseObject(object, 2);
    return 1;
}

int far StillDown(void)
{
    int buttons;

    buttons = 0;
    if (SwapMouseButton(0)) {
        if (ms_CheckKeyState(2) || ms_CheckKeyState(0x2d) ||
            ms_CheckKeyState(0x20))
            buttons = 1;
        if (ms_CheckKeyState(1) || ms_CheckKeyState(0x2e))
            buttons |= 2;
        SwapMouseButton(1);
    } else {
        if (ms_CheckKeyState(1) || ms_CheckKeyState(0x2d) ||
            ms_CheckKeyState(0x20))
            buttons = 1;
        if (ms_CheckKeyState(2) || ms_CheckKeyState(0x2e))
            buttons |= 2;
        SwapMouseButton(0);
    }
    return buttons;
}

int far WaitedEnough(long far *timer, int delay)
{
    int result;

    if (TickCount() < *timer)
        goto waited;
    if (*timer + delay <= TickCount())
        goto waited;
    result = 0;
    goto decided;
waited:
    result = 1;
decided:
    if (result) {
        *timer = TickCount();
    }
    return result;
}

void far gr_CenterStrInRectClear(struct Rect far *rect, char far *text)
{
    struct Rect r;
    int w;
    int x;

    r = *rect;
    w = font_StringWidth(text);
    x = (r.right - w + r.left) / 2;
    if (x < r.left)
        x = r.left;
    r.left = x;
    r.right = x + w;
    r.top += (r.bottom - font_FontHeight() - r.top) / 2;
    r.bottom = font_FontHeight() + r.top;
    font_PrintStr(r.left, r.top, text);
    if (rect->left < r.left)
        GBoxFill(rect->left, r.top, r.left - 1, r.bottom - 1, _backColor);
    if (rect->right > r.right)
        GBoxFill(r.right, r.top, rect->right - 1, r.bottom - 1, _backColor);
}

void far gr_CenterStrInRect(struct Rect far *rect, char far *text)
{
    struct Rect r;
    int w;
    int x;

    r = *rect;
    w = font_StringWidth(text);
    x = (r.right - w + r.left) / 2;
    if (x < r.left)
        x = r.left;
    r.left = x;
    r.right = x + w;
    r.top += (r.bottom - font_FontHeight() - r.top) / 2;
    r.bottom = font_FontHeight() + r.top;
    font_PrintStr(r.left, r.top, text);
}

int far PointInRect(struct Point far *point, struct Rect far *rect)
{
    if (ribbonBarHeight)
        return point->x < rect->right && point->x >= rect->left &&
               point->y >= rect->top && point->y < rect->bottom;
    return point->x <= rect->right && point->x >= rect->left &&
           point->y >= rect->top && point->y <= rect->bottom;
}

void far WaitHundredths(int count)
{
    long deadline = count * 10 + (long)GetTickCount();
    while (GetTickCount() < deadline)
        ;
}

int GetMousePos(void far *point)
{
    return GetCursorPos(point);
}

static long far lastTick;
static int far shiftHeld;
static int far countdown;

void far ButtonHeldInit(void)
{
    lastTick = TickCount();
    countdown = 2;
    shiftHeld = 0;
}

int far ButtonHeld(void)
{
    if (countdown) {
        if (TickCount() != lastTick) {
            countdown--;
            lastTick = TickCount();
        }
    } else {
        if (shiftHeld || StillDown())
            shiftHeld = 1;
        else
            shiftHeld = 0;
        if (shiftHeld && !StillDown())
            return 0;
    }
    return 1;
}

void ButtonHeldEnd(void)
{
    win_FlushEvents();
}

static int far colors[16] = {15,11,1,9,13,5,4,12,2,3,8,3,8,7,7,0};
int ConvColor(int color)
{
    if (displayType == 10)
        return (color & 0xf0) | colors[(color & 0x0f)];
    return color;
}

static int __based(__segname("PACK")) mainMenu = 0;
static int __based(__segname("PACK")) menus[10] = {0};
static int __based(__segname("PACK")) popups[10] = {0};
static StrList far * near menuData = 0;

void SetMenuItemState(int item, int state)
{
    CheckMenuItem(menus[((item & 0xf0) >> 4)],
                  item | 0xfd00,
                  state == 0x10 ? 8 : 0);
}

void SetMenuOptionState(int item, int state)
{
    CheckMenuItem(menus[((item & 0xf0) >> 4)],
                  item | 0xfd00,
                  state != 0 ? 8 : 0);
}

void SetMenuOptionText(int item, char far *text)
{
    ModifyMenu(menus[((item & 0xf0) >> 4)],
               item | 0xfd00,
               0,
               item | 0xfd00,
               text);
}

StrList far ms_LoadPopUpResource(int object, int far *entries)
{
    Handle h;
    unsigned char far *p;
    int count;
    StrList list;
    int i;
    unsigned char far *q;
    int len, total;

    h = db_LoadObject(object, 6, 1);
    if (h == 0) {
        WinPrintf("\nCouldn't load menu %d", object);
        *entries = 0;
        return 0;
    }
    p = (unsigned char far *)mem_Lock(h);
    p++;
    count = *p++;
    q = p;
    total = 0;
    for (i = 0; i < count; i++) {
        total += *q + 2;
        q += *q + 1;
    }
    list = (StrList)mem_malloc(total + (count + 1) * 4, "strptrs");
    q = (unsigned char far *)(list + count + 1);
    for (i = 0; i < count; i++) {
        len = *p;
        if (!len)
            break;
        list[i] = (char far *)q;
        *q = ' ';
        memcpy(q + 1, p + 1, len);
        q[len + 1] = 0;
        q += len + 2;
        p += len + 1;
    }
    list[i] = 0;
    mem_Unlock(h);
    *entries = i;
    return list;
}

static int near popupMenuIndex = 0;

int far InitMenu(int object)
{
    Handle h;
    int group, item, row, count;
    StrList far *outer;
    StrList titles, items, resource;
    char far *mark;

    h = db_LoadObject(object, 6, 0);
    if (!h)
        return 0;
    menuData = (StrList far *)mem_Lock(h);
    db_UnhookObject(object, 6);
    for (group = 0, outer = menuData; *outer; group++, outer++) {
        *(unsigned long far *)outer += (unsigned long)menuData;
        for (titles = *outer; *titles; titles++)
            *(unsigned long far *)titles += (unsigned long)menuData;
    }
    mainMenu = CreateMenu();
    for (group = 0, titles = menuData[0]; *titles; group++, titles++) {
        menus[group] = CreateMenu();
        for (item = 0, items = menuData[group + 1]; *items; item++, items++) {
            if (**items == '-')
                AppendMenu(menus[group], 0x800, (group << 4) + item + 0xfd01, 0);
            else if ((mark = strchr(*items, '#')) != 0) {
                *mark++ = 0;
                resource = ms_LoadPopUpResource(atoi(mark), &count);
                popups[popupMenuIndex] = CreatePopupMenu();
                for (row = 0; row < count; row++) {
                    if (*(resource[row] + 1) == '-')
                        AppendMenu(popups[popupMenuIndex], 0x800,
                                   ((popupMenuIndex | 0xff90) << 4) | (row + 1), 0);
                    else
                        AppendMenu(popups[popupMenuIndex], 0,
                                   ((popupMenuIndex | 0xff90) << 4) | (row + 1), resource[row] + 1);
                }
                mem_free(resource);
                AppendMenu(menus[group], 0x10, popups[popupMenuIndex], *items);
                popupMenuIndex++;
            } else
                AppendMenu(menus[group], 0, (group << 4) + item + 0xfd01, *items);
        }
        AppendMenu(mainMenu, 0x10, menus[group], *titles);
    }
    SetMenu(mainRootWnd, mainMenu);
    return 1;
}

int far ms_PopUpMenuResource(int x, int y, int resourceID, char far *selection)
{
    int count, i, menu;
    StrList items;
    Point point;

    items = ms_LoadPopUpResource(resourceID, &count);
    if (count > 0) {
        if (*selection > count)
            *selection = -1;
        menu = CreatePopupMenu();
        for (i = 0; i < count; i++) {
            if (*(items[i] + 1) == '-')
                AppendMenu(menu, 0x800, (i + 1) | 0xf900, 0);
            else
                AppendMenu(menu, 0, (i + 1) | 0xf900, items[i] + 1);
        }
        mem_free(items);
        point.x = x;
        point.y = y;
        ClientToScreen(MyGetTopWindow(rootWnd), &point);
        popUpMenuId = 0;
        if (TrackPopupMenu(menu, 0, point.x, point.y, 0, MyGetTopWindow(rootWnd), 0)) {
            DestroyMenu(menu);
            if (popUpMenuId) {
                *selection = popUpMenuId;
                return popUpMenuId;
            }
        } else
            DestroyMenu(menu);
    }
    return 0;
}

struct StrPos { int x, y; };
struct WinRect { int left, top, right, bottom; };
extern char far regName[];

extern int near YardMode;
extern int near MapPlane;
extern int near win_hwnd[];
extern void far MapToYard(void);
extern void far SetYardMode(int mode);
extern void far SetMapPlane(int plane);
extern void far DrawYard(void);
extern void far myDelay(unsigned long ticks);
extern void far win_LockWin(int objectNumber);
extern void far win_SetObjBitmap(int objectNumber, unsigned int bitmap);
extern void far win_Open(int window);
extern void far win_GetObjRect(int object, struct WinRect far *rect);
extern void far win_UnlockWin(int window);
extern long far MacTickCount(void);
extern void far DialogWaitInit(int waitValue);
extern int far DialogAbortOrCont(void);
extern int far mySongIsDone(void);
extern void far myBeginSong(int song, int priority);
extern void far MSClipStart(int window);
extern void far MSClipEnd(void);
extern void far win_DrawBitMap(int x, int y, unsigned int bitmap);
extern void far DialogDone(void);
extern void far win_Close(int window);

extern int far activeAppFlag;
typedef unsigned int HANDLE;
typedef HANDLE HDC, HRGN, HGDIOBJ;
typedef int BOOL;
extern HDC near clipDC;
extern int near _backColor;
extern struct StrPos far lastStrPos;
extern char far * far * far LoadStringAnt(int object);
extern void far SetPause(int pause);
extern int far MySetCapture(int window);
extern void far DialogClearWaitInit(void);
extern void far DialogClearWait(void);
extern unsigned long far TickCount(void);
extern int far WaitedEnough(long far *timer, int delay);
extern int far win_Events(void);
extern void far win_FlushEvents(void);
extern void win_DrawObjectNum(int objectNumber);
extern void far clip_ToRect(struct WinRect far *rect);
extern HRGN far pascal CreateRectRgn(int left, int top, int right, int bottom);
extern int far pascal SelectClipRgn(HDC dc, HRGN region);
extern BOOL far pascal DeleteObject(HGDIOBJ object);
extern void far win_SetColorFromObjNum(int object);
extern void far font_SetFont(int font);
extern int far font_FontHeight(void);
extern void far gr_JustifyStrInRect(struct WinRect far *rect, char far *string, int justify);
extern void far GBoxMove(int left, int top, int right, int bottom, int newLeft, int newTop);
extern void far GBoxFill(int left, int top, int right, int bottom, int color);
extern void far clip_Off(void);
extern void far free(void far *block);
extern void far db_PurgeObject(int object, int kind);
extern void far MyReleaseCapture(void);
extern unsigned int far custIDStrHandle;
extern unsigned int far mem_Alloc(unsigned long bytes, int kind, char far *name);
extern void far *mem_Lock(unsigned int handle);
extern int far mem_Unlock(unsigned int handle);
extern int far win_IsWinOpen(int window);


static int payoffPositions[6][2] = {
    { 0x4a, 0x48 }, { 0x42, 0x57 }, { 0x40, 0xaf },
    { 0x42, 0xbf }, { 0x7a, 0x9f }, { 0x7c, 0xb3 }
};

void far DrawSimPayoff(void)
{
    struct WinRect rect;
    long nextFrame;
    long deadline;
    int song;
    int row;
    int i;
    int x;
    int y;

    MapToYard();
    if (YardMode)
        SetYardMode(0);
    if (MapPlane)
        SetMapPlane(0);
    DrawYard();
    myDelay(0x96L);
    win_LockWin(0x1a00);
    win_SetObjBitmap(0x1a01, 0x3f48);
    win_Open(0x1a00);
    win_GetObjRect(0x1a01, &rect);
    win_UnlockWin(0x1a00);
    song = 0x4e23;
    row = 1;
    nextFrame = MacTickCount() + 0x1eL;
    deadline = MacTickCount() + 0x258L;
    DialogWaitInit(10);
    while (!DialogAbortOrCont()) {
        if (MacTickCount() >= deadline)
            break;
        if (mySongIsDone() && song < 0x4e25) {
            myBeginSong(song, 0x7e);
            song++;
        }
        if (MacTickCount() >= nextFrame) {
            nextFrame = MacTickCount() + 8L;
            for (i = 0; i < 6; i++) {
                x = payoffPositions[i][1] + rect.left;
                y = payoffPositions[i][0] + rect.top;
                MSClipStart(win_hwnd[26]);
                win_DrawBitMap(x, y, row + 0x3f52);
                MSClipEnd();
            }
            if (++row >= 3)
                row = 0;
        }
    }
    DialogDone();
    myDelay(0x12cL);
    win_Close(0x1a00);
}

void far AboutDialog(void)
{
    extern int far GamePaused;
    long count;
    char far * far *list;
    int n;
    long timer;
    struct WinRect rect;
    struct WinRect box;
    int line;
    unsigned pix;
    unsigned drawn;
    int height;
    int y;
    int idx;
    HRGN region;
    int oldPause;

    count = 0;
    oldPause = GamePaused;
    SetPause(1);
    win_Open(0x1f00);
    MySetCapture(win_hwnd[31]);
    list = LoadStringAnt(0x6a4);
    for (n = 0; list[n] != 0; n++)
        ;
    DialogClearWaitInit();
    for (;;) {
        timer = TickCount();
        DialogClearWait();
        while (!WaitedEnough(&timer, 0x5a)) {
            if (DialogAbortOrCont() || win_Events()) {
                if (count > 1)
                    goto out;
                win_FlushEvents();
                break;
            }
        }
        count++;
        win_GetObjRect(0x1f02, &rect);
        MSClipStart(win_hwnd[31]);
        win_DrawObjectNum(0x1f01);
        clip_ToRect(&rect);
        region = CreateRectRgn(rect.left, rect.top, rect.right, rect.bottom);
        SelectClipRgn(clipDC, region);
        DeleteObject(region);
        MSClipEnd();
        win_SetColorFromObjNum(0x1f02);
        line = 0;
        pix = 0;
        drawn = 0;
        while (line < n) {
            if (!activeAppFlag)
                break;
            timer = TickCount();
            DialogClearWait();
            while (!WaitedEnough(&timer, (line == 0 && pix == 1) ? 0x36 : 1)) {
                if (DialogAbortOrCont() || win_Events()) {
                    if (count > 3)
                        goto out;
                    win_FlushEvents();
                    break;
                }
            }
            count++;
            font_SetFont(4);
            height = font_FontHeight();
            MSClipStart(win_hwnd[31]);
            win_GetObjRect(0x1f02, &rect);
            region = CreateRectRgn(rect.left, rect.top, rect.right, rect.bottom);
            SelectClipRgn(clipDC, region);
            DeleteObject(region);
            win_SetColorFromObjNum(0x1f02);
            y = rect.top - pix;
            idx = line;
            if (drawn) {
                GBoxMove(rect.left, rect.top + 1, rect.right, rect.bottom, rect.left, rect.top);
                y += rect.bottom - rect.top;
                idx += (rect.bottom - rect.top + height - 1) / height;
                if (idx < n && *list[idx] != 0) {
                    box.top = y;
                    box.bottom = box.top + height;
                    box.left = rect.left;
                    box.right = rect.right;
                    gr_JustifyStrInRect(&box, list[idx], 3);
                    GBoxFill(lastStrPos.x, y, rect.right, height + y, _backColor);
                } else {
                    GBoxFill(rect.left, y, rect.right, height + y, _backColor);
                }
                if (idx - 1 < n && *list[idx - 1] != 0) {
                    box.top = y - height;
                    box.bottom = box.top + height;
                    box.left = rect.left;
                    box.right = rect.right;
                    gr_JustifyStrInRect(&box, list[idx - 1], 3);
                    GBoxFill(lastStrPos.x, y - height, rect.right, y, _backColor);
                }
            } else {
                for (; y < rect.bottom; idx++, y += height) {
                    if (idx < n && *list[idx] != 0) {
                        box.top = y;
                        box.bottom = box.top + height;
                        box.left = rect.left;
                        box.right = rect.right;
                        gr_JustifyStrInRect(&box, list[idx], 3);
                        GBoxFill(lastStrPos.x, y, rect.right, height + y, _backColor);
                    } else {
                        GBoxFill(rect.left, y, rect.right, height + y, _backColor);
                    }
                }
            }
            MSClipEnd();
            if (++pix == height) {
                pix = 0;
                line++;
            }
            font_SetFont(0);
            drawn = 1;
        }
        clip_Off();
        MSClipStart(win_hwnd[31]);
        win_DrawObjectNum(0x1f02);
        MSClipEnd();
    }
out:
    DialogDone();
    free((char far *)list);
    db_PurgeObject(0x6a4, 4);
    win_FlushEvents();
    MyReleaseCapture();
    win_Close(0x1f00);
    SetPause(oldPause);
}

void far ShowIntro(void)
{
    char far *customerText;
    int dialogState;
    int divisor;
    win_FlushEvents();
    win_Open(0x300);
    MySetCapture(win_hwnd[3]);
    myBeginSong(0x2711, 0x7e);
    custIDStrHandle = mem_Alloc(30L, 1, "Malloc");
    customerText = (char far *)mem_Lock(custIDStrHandle);
    dialogState = 0;
    {
        int i;
        int rem8;
        int v;
        for (i = 0; i < 256; ++i) {
            rem8 = i % 8;
            v = customerText[rem8];
            divisor = 30;
            { signed char tableByte = regName[i % divisor];
              v = v + tableByte; }
            v = v + i;
            customerText[rem8] = (char)(v % 10 + 48);
        }
    }
    customerText[8] = 0;
    mem_Unlock(custIDStrHandle);
    DialogWaitInit(0x28);
    if (win_IsWinOpen(0x300)) {
        do {
            if (dialogState)
                break;
            if (win_Events() || DialogAbortOrCont())
                dialogState = 1;
        } while (win_IsWinOpen(0x300));
    }
    MyReleaseCapture();
    win_Close(0x300);
    DialogDone();
    win_FlushEvents();
}

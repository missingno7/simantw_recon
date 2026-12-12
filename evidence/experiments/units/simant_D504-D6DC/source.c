struct WinRect { int left, top, right, bottom; };
extern void far *near win_handles[];
extern int far TutLesson, TutGiven;

extern int near YardMode;
extern int near MapPlane;
extern int near win_hwnd[];
extern void far MapToYard(void);
extern void far SetYardMode(int mode);
extern void far SetMapPlane(int plane);
extern void far win_Open(int window);
extern void far MSClipStart(int window);
extern void far MSClipEnd(void);

extern void far SetPause(int pause);
extern void far db_PurgeObject(int object, int kind);
extern void far *mem_Lock(unsigned int handle);
extern int far mem_Unlock(unsigned int handle);
extern int far win_IsWinOpen(int window);
extern unsigned int far db_LoadObject(int object, int kind, int lock);
extern void far Punt(char far *message, ...);
extern unsigned char near YardPats[24];
extern unsigned char near DMPat[];
extern void far WinPrintf(char far *text);
extern int near rootWnd;
extern int far pascal MessageBox(int window, char far *text, char far *caption, unsigned style);
extern int far SaveGame(int mode);
extern void far pascal InvalidateRect(int window, void far *rect,
                                      int erase);
extern void far OpenCasteWindow(void);
extern void far OpenModeWindow(void);
extern void far YardToMap(void);
extern void far SetMapTitle(void);
extern void far OpenEditWindow(void);
extern int far CurGameType;
extern int far CurGameTool;
extern int far CurExpTool;
extern int far JustXfered;
extern int far LayDownQueenMode;
extern int far gGameNeedsSaving;
extern int near QueenStorageB;
extern int near MePlane;
extern int near MeLocX;
extern int near MeLocY;
extern int far editForce;
extern int far DoScenario(int scenario);
extern void far EditMessage(long position, int a, int b, int mode);
extern int far LoadGame(int a, int b);
extern void far EndLifeTransferMode(void);
extern void far EndTargetMode(void);
extern void far win_SetButtonBitmaps(int object, unsigned int up,
                                     unsigned int down);
extern void far win_SetObjSelectedState(int object, int selected);
extern void far SetDefaultWindPrompt(int mode);
extern void far SetEditWinTitle(char far *title);
extern void UpdateLayQueenModeDisplay(void);
extern void far RandYard(void);
extern int far win_IsWinZoomed(int window);
extern void far win_Zoom(int window);
extern int far CenterEdit(int x, int y);
extern void far EraseMapCursor(void);
extern void far DrawMapCursor(void);
extern void far UpdateEdit(void);
extern void ClearBookmarks(void);
extern void far ClearLastFileName(void);

void far LoadMonoPats(void)
{
    unsigned int h;
    unsigned char far *src;
    unsigned char far *dst;
    int n;
    int i;

    h = db_LoadObject(0x2710, 0x16, 0);
    src = mem_Lock(h);
    if (h == 0 || *(int far *)src != 0x300)
        Punt("Cannot load monochrome patterns.");
    src += 2;
    dst = YardPats;
    n = 0x18;
    for (i = 0; i < n; i++)
        *dst++ = ~*src++;
    mem_Unlock(h);
    db_PurgeObject(0x2710, 0x16);
    h = db_LoadObject(0x271a, 0x16, 0);
    if (h == 0)
        Punt("Cannot load monochrome patterns.");

    src = mem_Lock(h);
    n = ((char far *)src)[1] << 3;
    src += 2;
    dst = DMPat;
    for (i = 0; i < n; i++)
        *dst++ = ~*src++;
    mem_Unlock(h);
    db_PurgeObject(0x271a, 0x16);
}

void Quit(void)
{
    WinPrintf("JunkRoutine: Quit\n");
}

static int quitFlag = 0;

int far MenuQuit(void)
{
    if (quitFlag == 0) {
        switch (MessageBox(rootWnd, "Do you want to save the current ant hill?", "SimAnt Quit", 0x1123)) {
        case 6:
            if (SaveGame(0) != 0) {
                quitFlag = 1;
                return 1;
            }
            /* A failed save cancels the quit request. */
        case 2:
            return 0;
        default:
            quitFlag = 1;
            return 1;
        }
    }
    return 1;
}

void far SetDefaultWindows(void)
{
    OpenCasteWindow();
    InvalidateRect(win_hwnd[19], 0, 0);
    OpenModeWindow();
    InvalidateRect(win_hwnd[18], 0, 0);
    SetMapPlane(MapPlane);
    if (MapPlane != 0) {
        if (!win_IsWinOpen(0x100))
            YardToMap();
    } else {
        if (!win_IsWinOpen(0x1900))
            MapToYard();
    }
    SetMapTitle();
    OpenEditWindow();
}

int far NewGame(int flag)
{
    extern int far GamePaused;
    int r;
    int oldPause = GamePaused;

    gGameNeedsSaving = 0;
    for (;;) {
        SetPause(1);
        r = DoScenario(flag);
        SetPause(oldPause);
        EditMessage(0L, -2, -1, 1);
        if (r == 0x205)
            return -1;
        if (r == 0x207) {
            if (LoadGame(0, 0) == 0)
                continue;
            r = 1;
        } else {
            switch (r) {
            case 0x202:
                r = 1;
                break;
            case 0x203:
                r = 2;
                break;
            case 0x204:
                r = 3;
                break;
            case 0x206:
                r = 0;
                break;
            }
            if (r >= 0 && r < 4) {
                CurGameType = r;
                if (CurGameTool == 10)
                    EndLifeTransferMode();
                else if (CurGameTool == 11)
                    EndTargetMode();
                if (win_handles[34]) {
                    if (CurGameType == 3) {
                        CurExpTool = 0;
                        win_SetButtonBitmaps(0x220a, 0x38d6, 0x38a4);
                    } else
                        win_SetButtonBitmaps(0x220a, 0x3888, 0x3856);
                    win_SetObjSelectedState(0x220a, 0);
                }
                SetDefaultWindPrompt(1);
                SetEditWinTitle(0L);
                QueenStorageB = 0;
                JustXfered = 1;
                LayDownQueenMode = 1;
                UpdateLayQueenModeDisplay();
                RandYard();
                if (CurGameType == 0) {
                    TutLesson = 1;
                    TutGiven = 0;
                    if (flag == 0)
                        win_Open(0);
                }
            }
        }
        break;
    }
    SetDefaultWindows();
    SetMapPlane(MePlane);
    if (!MePlane)
        SetYardMode(YardMode);
    else if (!win_IsWinOpen(0x100))
        YardToMap();
    if (r == 0 && !win_IsWinZoomed(0))
        win_Zoom(0);
    if (CenterEdit(MeLocX, MeLocY) && win_IsWinOpen(0x100)) {
        MSClipStart(win_hwnd[1]);
        EraseMapCursor();
        DrawMapCursor();
        MSClipEnd();
    }
    editForce = 1;
    UpdateEdit();
    ClearBookmarks();
    ClearLastFileName();
    gGameNeedsSaving = 0;
    return r;
}

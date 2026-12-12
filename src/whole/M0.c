/* Windows application, message dispatch, simulation timer and startup. */
#define MAKEINTRESOURCE(id) ((char far *)(unsigned long)(id))
#define POST_OFF(p) ((unsigned int)(unsigned long)(void far *)(p))
#define POST_SEG(p) ((unsigned int)(((unsigned long)(void far *)(p)) >> 16))
#define flags1 flags24
#define flags2 flags25
typedef void (far *WindowProc)(void);
typedef long (far pascal *WNDPROC)(unsigned, unsigned, unsigned, long);
typedef void (far *PaintCallback)(void);
struct Point { int x, y; };
struct BookMark { int object; struct Point location; int y, flags; };
struct WinButtonObject {
    unsigned char reserved1[0x1c];
    unsigned char flagsLo;
    unsigned char reserved1d_1f[3];
    union {
        unsigned int group;
        struct {
            unsigned char groupLow;
            unsigned char type;
        } bytes;
    } groupType;
    unsigned char reserved22_23[2];
    unsigned int flags24 : 8;
    unsigned int flags25 : 8;
};
struct Rect {
    int left;
    int top;
    int right;
    int bottom;
};
struct WndClass {
    unsigned int style;
    WNDPROC lpfnWndProc;
    int cbClsExtra;
    int cbWndExtra;
    unsigned int hInstance;
    unsigned int hIcon;
    unsigned int hCursor;
    unsigned int hbrBackground;
    char far *lpszMenuName;
    char far *lpszClassName;
};
struct MSG {
    int hwnd;
    unsigned int message;
    unsigned int wParam;
    long lParam;
    unsigned long time;
    int pt_x;
    int pt_y;
};
struct WinRect {
    int left;
    int top;
    int right;
    int bottom;
};
struct UserEvent {
    unsigned char reserved1[8];
    int x;
    int y;
    unsigned char reserved2[4];
};
struct EditEvent {
    char reserved[8];
    int value;
    char reserved2[2];
    int message;
};
struct HistEvent { char reserved[12]; unsigned int message; };
struct KeyEvent {
    unsigned char scanCode;
    unsigned char keyCode;
    unsigned int keyState;
    unsigned int reserved4;
    unsigned int state;
    unsigned int x;
    unsigned int y;
    unsigned int object;
    unsigned int reserved14;
};
struct MenuAction {
    int unused0, unused1, unused2, unused3, unused5, unused6, entry, unused7;
};
struct NCB {
    char command;
    unsigned char retcode;
    unsigned char lsn;
    unsigned char number;
    void far *buffer;
    unsigned int length;
    char callName[16];
    char name[16];
    unsigned char receiveTimeout;
    unsigned char sendTimeout;
    void (far *post)(void);
    unsigned char lana;
    char commandComplete;
    unsigned char reserved[14];
};
struct ProcessPostWork {
    struct NCB far *localNCB;
    int sendResult;
    unsigned int length;
};
struct NetbiosControlBlock {
    unsigned char command;
    unsigned char immediateStatus;
    unsigned char reserved[0x2f];
    unsigned char finalStatus;
};
struct WRect { int left, top, right, bottom; };
struct WindowObject { unsigned char header[8]; int left, top, right, bottom; };
struct WBucket {
    int outerRight, outerBottom, innerRight, innerBottom;
    unsigned char reserved[0x24];
    struct WindowObject far *rects[256];
};
struct MinMaxInfo {
    int reservedX, reservedY;
    int maxSizeX, maxSizeY;
    int maxPositionX, maxPositionY;
    int minTrackSizeX, minTrackSizeY;
    int maxTrackSizeX, maxTrackSizeY;
};
struct WPaintInfo {
    unsigned dc;
    int erase;
    struct WRect paintRect;
    int restore;
    int incremental;
    unsigned char reserved[16];
};
struct WinBucket {
    unsigned char header[0x2c];
    struct WinRect far *rects[256];
};
struct WinPoint { int x, y; };
struct WinMsg { int hwnd, message, wParam; long lParam; unsigned long time; struct WinPoint point; };
extern unsigned far wSoundBlasterMsg;
extern void far MciMessage(unsigned,long);
extern int far pascal GetVersion(void);
extern char far *far versionStr;
extern int far NbSend(void far *,int,char);
extern char far SimAntClientNum;
extern void far UpdateYard(void);
extern int far WaitedEnough(long far *, int);
extern int far SpidOn;
extern char __based(__segname("SIMANT_DATA_GROUP")) regName[];
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) Cheats[][4];
extern void far win_Open(int window, ...);
extern void far IBMInitStuff(char far *);
extern void far EditMessage(char far *, int, int, int);
extern void far win_PrintfAtObj(int, ...);
extern int far win_GetEvent(void far *);
extern void far _win_SetProxItem(int);
extern int far NbReceive(char, void far *, void far *);
extern void far pascal GetClientRect(int, void far *);
extern void far pascal GetWindowRect(int, void far *);
extern int far pascal ClientToScreen(int, void far *);
extern int far pascal ScreenToClient(int, void far *);
extern int far win_FindObject(int, void far *);
extern void far win_GetObjRect(int, void far *);
extern int far pascal PeekMessage(void far *,int,unsigned,unsigned,unsigned);
extern void far pascal SetTimer(int,unsigned,unsigned,WindowProc);
extern int far pascal GetMessage(void far *,int,unsigned,unsigned);
extern int far pascal TranslateAccelerator(int,int,void far *);
extern int far pascal TranslateMessage(void far *);
extern long far pascal DispatchMessage(void far *);
extern int far GamePaused;
extern int far OptionStates[];
extern void far win_SetObjSelectedState(int object, int selected);
extern void far win_SetButtonBitmaps(int objectNumber, unsigned int bitmapUp,
                                     unsigned int bitmapDown);
extern void far win_LockWin(int objectNumber);
extern struct WinButtonObject far * far win_ObjAddr(int objectNumber);
extern void far win_UnlockWin(int objectNumber);
extern struct BookMark __based(__segname("SIMANT_DATA_GROUP")) bookMark[7];
extern int near win_hwnd[];
extern long far editMessage;
extern long far mapMessage;
extern long far mapMessageRemoveTime;
extern void far MSClipStart(int window);
extern long far TickCount(void);
extern void far font_SetFont(int font);
extern int far ConvColor(int color);
extern void far win_FillObjRect(int object, int color);
extern void far MSClipEnd(void);
extern int near rootWnd;
extern int far hHelpCursor;
extern char far helpFile[];
extern int far pascal GetKeyState(int key);
extern unsigned int far pascal SetCursor(unsigned int cursor);
extern int far pascal WinHelp(int window, char far *file, unsigned int command, unsigned long data);
extern unsigned int far pascal GetClassWord(unsigned int window, int index);
extern int far pascal GetNextWindow(int window, int relation);
extern int far pascal GetWindow(int window, int relation);
extern int far pascal IsWindowVisible(int window);
extern void far pascal BringWindowToTop(int window);
extern int near hInst;
extern int near ribbonBarWnd;
extern WindowProc far pascal MakeProcInstance(WindowProc procedure,
                                              int instance);
extern void far pascal FreeProcInstance(WindowProc procedure);
extern int far pascal EnumChildWindows(int parent, WindowProc procedure,
                                       unsigned long parameter);
extern int far pascal InvalidateRect(int window, void far *rect,
                                     unsigned flags);
extern unsigned long far pascal GetTickCount(void);
extern unsigned int far pascal LoadCursor(unsigned int instance,
                                          char far *name);
extern unsigned int near magCursor;
extern unsigned int near rockCursor;
extern unsigned int near digCursor;
extern unsigned int near antCursor;
extern unsigned int near foodCursor;
extern unsigned int near dropCursor;
extern unsigned int near sprayCursor;
extern int far win_IsWinInFront(int window);
extern int far pascal GetAsyncKeyState(int key);
extern int far CurGameType;
extern int far CurExpTool;
extern unsigned int near mainRootWnd;
extern int near screenWidth;
extern int near screenHeight;
extern int far pascal GetSystemMetrics(int index);
extern int far pascal CreateWindow(char far *className, char far *windowName,
    unsigned long style, int x, int y, int width, int height,
    int parent, int menu, int instance, void far *param);
extern int far pascal SetProp(int window, char far *name, int data);
extern void far pascal ShowWindow(int window, int command);
extern void far pascal UpdateWindow(int window);
extern unsigned char near CTab[144];
extern unsigned char near HTab[208];
extern unsigned char near LTab[32];
extern unsigned char near CTabB[24];
extern unsigned char near CTabR[24];
extern unsigned char near PherColorTab[16];
extern unsigned int far pascal LoadIcon(unsigned int instance, char far *name);
extern unsigned int far pascal GetStockObject(int object);
extern unsigned int far pascal RegisterClass(struct WndClass far *wndClass);
extern unsigned int far ncbHead;
extern unsigned int far ncbSegment[];
extern unsigned int far ncbOffset[];
extern unsigned int far ncbTail;
extern int far NbCall(char far *name2, char far *name1, int len2, int len1);
extern int far NbHangUp(char session);
extern unsigned char near MapA[128][64];
extern unsigned char near MapB[128][64];
extern unsigned char near MapR[128][64];
extern unsigned char near LifeA[128][64];
extern unsigned char near LifeB[128][64];
extern unsigned char near LifeR[128][64];
extern unsigned char near ForSaleState[];
extern unsigned char near DataBlockEnd[];
extern unsigned char near _ctype[];
extern unsigned char near mouse_state;
extern int far MyGetTopWindow(int window);
extern unsigned int far pascal GetProp(int window, char far *name);
extern int far pascal GetCursorPos(void far *point);
extern void far win_SetGroupSelectedObj(int group, int selected, int object);
extern void far WinPrintf(char far *format, ...);
extern void far WaitHundredths(int hundredths);
extern int far YellowCommandKey(int key);
extern void far CheatKeys(int index);
extern unsigned int far pascal MapVirtualKey(unsigned int key,
                                              unsigned int mapType);
extern int far pascal SetCursorPos(int x, int y);
extern void far win_Close(int window);
extern struct WinButtonObject far * far win_WinAddr(int window);
extern int near MapPlane;
extern void far movedata(unsigned int sourceSegment,
                         unsigned int sourceOffset,
                         unsigned int destinationSegment,
                         unsigned int destinationOffset,
                         unsigned int count);
extern void far NbFinalStatus(
    struct NetbiosControlBlock far *ncb);
extern unsigned int far NbPostListen(char far *name, char far *callName,
                                     unsigned char session,
                                     unsigned char number,
                                     void far *post);
extern unsigned int far NbPostReceiveAny(unsigned char session,
                                         unsigned char far *buffer,
                                         unsigned int length,
                                         unsigned long timeout);
extern struct WinBucket far * near win_handles[];
extern unsigned char near displayType;
extern int far UDcntr;
extern int far UDMapFlip;
extern void far SetDebugFlag(int value);
extern void PopMsg(char far *text);
extern void far SetUpPalette(int enabled);
extern void far win_Recalc(int window);
extern void far db_SetDataBase(char far *name);
extern void far snd_Install(void);
extern void far LoadMonoPats(void);
extern void far ShowIntro(void);
extern void far CustomerIDDialog(void);
extern int far NewGame(int firstGame);
extern void far Quit(char far *message, int code);
extern void far SetMenuEntries(void);
extern int far pascal FindWindow(char far *className, char far *windowName);
extern int far pascal GetDC(int window);
extern int far pascal ReleaseDC(int window, int dc);
extern int far pascal Escape(int dc, int count, int function, void far *input, void far *output);
extern int far pascal GetDeviceCaps(int dc, int index);
extern int far pascal SetWindowPos(int window, int after, int x, int y, int width, int height, int flags);
extern int far pascal GetProfileInt(char far *section, char far *key, int defaultValue);
extern int far pascal WriteProfileString(char far *section, char far *key, char far *value);
extern int far pascal LoadAccelerators(int instance, char far *name);
extern int far pascal GetCapture(void);
extern void far pascal ReleaseCapture(void);
extern int far sprintf(char far *buffer, char far *format, ...);
extern int far memcmp(const void far *, const void far *, unsigned int);
extern int far IsGameOver;
extern int far BlackWon;
extern unsigned long far gameCycles;
extern int far SimAntClientFlag;
extern int far SimAntServerFlag;
extern int far MeMoveMe;
extern int far CurGameTool;
extern int far GameSpeed;
extern int far SpeedDelayVals[];
extern int far pascal IsIconic(int window);
extern unsigned int far pascal SetClassWord(int window, int index,
                                             unsigned int value);
extern int far SRand1(int range);
extern void far DoAntSim(void);
extern void myServiceSong(void);
extern int far win_IsWinOpen(int window);
extern void far UpdateYardMessage(void);
extern int far pascal KillTimer(int window, unsigned int timer);
extern int far pascal RemoveProp(int window, char far *name);
extern int far pascal DestroyWindow(int window);
extern void far pascal PostQuitMessage(int code);
extern void far snd_Deinstall(void);
extern void far ClosePalette(void);
extern void far GCloseFonts(void);
extern unsigned int far mem_Alloc(unsigned long bytes, int kind, char far *name);
extern void far mem_Free(int handle);
extern void far *mem_Lock(unsigned int handle);
extern int far mem_Unlock(unsigned int handle);
extern unsigned int far strlen(char far *text);
extern int far MySetCapture(int window);
extern void far ButtonHeldInit(void);
extern void far SetPause(int pause);
extern void far ButtonHeldEnd(void);
extern void far MyReleaseCapture(void);
extern unsigned int win_GetProxEvent(void);
extern void far DrawMap(void);
extern void far OpenModeWindow(void);
extern void far OpenCasteWindow(void);
extern void far OpenHistoryWindow(void);
extern void far OpenInfoWindow(void);
extern void far MysteryButton(void);
extern void far YardToMap(void);
extern void far GotoMyAnt(void);
extern int far SaveGame(int mode);
extern int far pascal PtInRect(struct WinRect far *rect, struct Point point);
extern struct Point far MapPnt;
extern int far MapMode;
extern int near YardMode;
extern int near editHeight;
extern int near editWidth;
extern void far myBeginSound(int a, int b, int c);
extern void far pascal SetFocus(int window);
extern void far MapToYard(void);
extern void far SetYardMode(int mode);
extern void far SetMapModeAnt(int y);
extern void far GotoMapPoint(int object, int x, int y);
extern void far ProcEditEvent(struct KeyEvent far *event);
extern void far ProcMapEvent(struct EditEvent far *event);
extern void far ProcInfoEvent(struct KeyEvent far *event);
extern void far ProcModeEvent(struct KeyEvent far *event);
extern void far ProcCasteEvent(struct KeyEvent far *event);
extern void far ProcYardEvent(struct KeyEvent far *event);
extern void far ProcHistoryEvent(struct HistEvent far *event);
extern void far ProcMapRibbonEvent(struct EditEvent far *event);
extern void far ProcYardRibbonEvent(struct KeyEvent far *event);
extern unsigned long __based(__segname("SIMANT_DATA_GROUP")) userButtonHelpId[16];
extern int near MePlane;
extern int near MeLocX;
extern int near MeLocY;
extern int far editForce;
extern int far MenuQuit(void);
extern void far ProcMenuHelp(int entry);
extern void far ProcMenu(struct MenuAction far *action);
extern void far SetMapPlane(int plane);
extern int far LoadGame(int a, int b);
extern int far CenterEdit(int x, int y);
extern void far EraseMapCursor(void);
extern void far DrawMapCursor(void);
extern void far UpdateEdit(void);
extern unsigned long far mem_Size(unsigned int handle);
extern unsigned long far pascal GlobalCompact(unsigned long minFree);
extern double far sqrt(double x);
extern int far popUpMenuId;
extern int near paletteH;
extern long far PaintStuff(int window, int message, unsigned int wParam,
                    unsigned long lParam, PaintCallback callback);
extern void far SoundBlasterMessage(unsigned int wMsg, unsigned long dwParam);
extern void far UpdateEditIfBufInvalid(void);
extern void far UpdateAllWindows(void);
extern void far DrawYardData(void);
extern void far DrawMapData(void);
extern void far UpdateLayQueenModeDisplay(void);
extern void far StopSong(void);
extern void far DoEditScroll(unsigned, unsigned, unsigned, long);
extern void far win_FlushEvents(void);
extern void win_ObjInv(int objectNumber);
extern void far win_Swap(int first, int second);
extern int far pascal BeginPaint(int window, void far *paint);
extern int far pascal EndPaint(int window, void far *paint);
extern int far pascal FillRect(int dc, struct WRect far *rect, int brush);
extern int far pascal TextOut(int dc, int x, int y, char far *text, int count);
extern unsigned long far pascal GetTextExtent(int, char far *, int);
extern int far pascal SetCapture(int window);
extern long far pascal SendMessage(int hwnd, unsigned int msg, unsigned int wParam, long lParam);
extern int far pascal IsZoomed(unsigned);
extern unsigned long far pascal GetFreeSpace(unsigned int flags);
extern int far pascal GetWindowText(unsigned, char far *, int);
extern int far pascal WindowFromPoint(struct Point);
extern int far pascal SelectPalette(int dc, int palette, int forceBackground);
extern int far pascal RealizePalette(int dc);
extern int far openSub;
extern int far lastSubState;
extern int far pascal MessageBox(int window, char far *text,
                                 char far *caption, unsigned style);
extern long far pascal DefWindowProc(int window, int message,
                                     unsigned int wParam, unsigned long lParam);

int near bHelp = 0;
int near mapUserButton[8] = {15, 0, 1, 3, 7, 6, 5, 10};
int near yardUserButton[8] = {15, 0, 1, 3, 7, 6, 5, 10};
int near paletteFlag = 0;
int near activeAppFlag = 1;
int near captureWnd = 0;
int near fileWaitFlag = 0;
int near theNetBiosBufferH = 0;
char far *near theNetBiosBuffer = 0;
WindowProc near lpTimerFunc = 0;
static int near simulationStops = 0;
#define GAME_DATA __based(__segname("SIMANT_MAIN_GROUP"))
char far * GAME_DATA graphicsName = "nt";
char far * GAME_DATA notEnoughMemoryStr =
    "Sorry, not enough memory to run.  Please see your SimAnt addendum for\n"
    "more information on how to free up memory on your system.";
char far * GAME_DATA usageStr = "\nBAD SWITCH\nUSAGE: SimAnt [/d{EeTHMm2V}] [/s{NABCI}]";
char far * GAME_DATA configFileMissingStr = "SimAnt configuration file missing";
char far * GAME_DATA configFileName = "simant.cfg";
char far * GAME_DATA helpFileName = "simant.hlp";

void StopSimulation(void)
{
    unsigned char message[18];

    if (simulationStops == 0) {
        KillTimer(rootWnd, 0);
        while (PeekMessage(message, 0, 0x113, 0x113, 3))
            ;
    }
    ++simulationStops;
}

void RestartSimulation(void)
{
    --simulationStops;
    if (simulationStops == 0)
        SetTimer(rootWnd, 0, 0x11, lpTimerFunc);
}

void far CleanUp(void)
{
    struct MSG message;
    int i;

    KillTimer(rootWnd, 0);
    while (PeekMessage(&message, 0, 0x113, 0x113, 3)) {
    }
    for (i = 0; i < 40; i++) {
        if (win_hwnd[i]) {
            RemoveProp(win_hwnd[i], "INDEX");
            DestroyWindow(win_hwnd[i]);
            win_hwnd[i] = 0;
        }
    }
    snd_Deinstall();
    WinHelp(rootWnd, helpFile, 2, 0L);
    ClosePalette();
    GCloseFonts();
    DestroyWindow(rootWnd);
    rootWnd = 0;
    if (ribbonBarWnd)
        ribbonBarWnd = 0;
    RemoveProp(mainRootWnd, "INDEX");
    DestroyWindow(mainRootWnd);
    mainRootWnd = 0;
    PostQuitMessage(0);
}

static unsigned int near decodedHandle = 0;

char far * far DecodeString(char far *source)
{
    unsigned int i;
    register char far *destination;

    i = 0;
    if (decodedHandle != 0) {
        mem_Unlock(decodedHandle);
        mem_Free(decodedHandle);
    }
    decodedHandle = mem_Alloc((unsigned long)strlen(source), 1, "decode");
    destination = (char far *)mem_Lock(decodedHandle);
    for (; source[i] != 0; ++i) {
        signed char c = source[i];
        destination[i] = (char)((c << 4) ^ (((c << 4) ^ (c >> 4)) & 0x0f));
    }
    destination[i] = 0;
    return destination;
}

void far DoUserButtonUpdate(int button, int object)
{
    switch (button) {
    case 5:
        win_SetObjSelectedState(object, GamePaused);
        break;
    case 7:
        win_SetObjSelectedState(object, OptionStates[1]);
        break;
    case 9:
        win_SetObjSelectedState(object, OptionStates[2]);
        break;
    case 10:
        win_SetObjSelectedState(object, OptionStates[5]);
        break;
    case 11:
        win_SetObjSelectedState(object, OptionStates[0]);
        break;
    case 12:
        win_SetObjSelectedState(object, OptionStates[3]);
        break;
    case 13:
        win_SetObjSelectedState(object, OptionStates[4]);
        break;
    }
}

void far UpdateUserButtons(void)
{
    int i;

    if (win_hwnd[34] || win_hwnd[35]) {
        for (i = 0; i < 8; i++) {
            DoUserButtonUpdate(mapUserButton[i], 0x2210 + i);
            DoUserButtonUpdate(yardUserButton[i], 0x230b + i);
        }
    }
}

void far SetUserButton(int object, int button)
{
    extern int far showTrails;
    struct WinButtonObject far *obj;

    win_SetButtonBitmaps(object, button + 0x3889, button + 0x3857);
    win_LockWin(object);
    obj = win_ObjAddr(object);
    switch (button) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 6:
    case 8:
    case 14:
    case 15:
        obj->flags1 &= ~8;
        obj->flags2 |= 8;
        win_SetObjSelectedState(object, 0);
        break;
    case 4:
        obj->flags1 |= 8;
        obj->flags2 &= ~8;
        win_SetObjSelectedState(object, showTrails);
        break;
    case 5:
        obj->flags1 |= 8;
        obj->flags2 &= ~8;
        win_SetObjSelectedState(object, GamePaused);
        break;
    case 7:
        obj->flags1 |= 8;
        obj->flags2 &= ~8;
        win_SetObjSelectedState(object, OptionStates[1]);
        break;
    case 9:
        obj->flags1 |= 8;
        obj->flags2 &= ~8;
        win_SetObjSelectedState(object, OptionStates[2]);
        break;
    case 10:
        obj->flags1 |= 8;
        obj->flags2 &= ~8;
        win_SetObjSelectedState(object, OptionStates[5]);
        break;
    case 11:
        obj->flags1 |= 8;
        obj->flags2 &= ~8;
        win_SetObjSelectedState(object, OptionStates[0]);
        break;
    case 12:
        obj->flags1 |= 8;
        obj->flags2 &= ~8;
        win_SetObjSelectedState(object, OptionStates[3]);
        break;
    case 13:
        obj->flags1 |= 8;
        obj->flags2 &= ~8;
        win_SetObjSelectedState(object, OptionStates[4]);
        break;
    }
    win_UnlockWin(object);
}

void far DoUserButton(int object, int button)
{
    extern int far showTrails;
    struct UserEvent event;
    struct WinRect rect;
    struct Point pt;
    int far *tableBase;
    int savedGamePaused;
    int heldProx;

    tableBase = ((unsigned)object >> 8) == 0x22 ? mapUserButton : yardUserButton;

    if (GetAsyncKeyState(0x11) & 0x8000) {
        savedGamePaused = GamePaused;
        win_GetObjRect(object, &rect);
        win_Open(0x2400, rect.left, 0);
        MySetCapture(win_hwnd[36]);
        _win_SetProxItem(tableBase[button] + 0x2402);
        ButtonHeldInit();
        SetPause(1);
        do {
            ;
        } while (!win_GetEvent(&event));
        ButtonHeldEnd();
        SetPause(savedGamePaused);
        MyReleaseCapture();
        heldProx = win_GetProxEvent();
        _win_SetProxItem(0x2400);
        GetWindowRect(win_hwnd[36], &rect);
        win_Close(0x2400);
        pt.x = event.x;
        pt.y = event.y;
        ClientToScreen(win_hwnd[36], &pt);
        if (PtInRect(&rect, pt)) {
            tableBase[button] = heldProx - 0x2402;
            if (GetAsyncKeyState(0x10) & 0x8000) {
                SetUserButton(object, tableBase[button]);
            } else {
                mapUserButton[button] = yardUserButton[button] = heldProx - 0x2402;
                SetUserButton(object, tableBase[button]);
                if (((unsigned)object >> 8) == 0x22)
                    SetUserButton(object + 0xfb, tableBase[button]);
                else
                    SetUserButton(object - 0xfb, tableBase[button]);
            }
        }
        return;
    }

    switch (*(int far *)(tableBase + button)) {
    case 0:
        OpenModeWindow();
        break;
    case 1:
        OpenCasteWindow();
        break;
    case 2:
        OpenHistoryWindow();
        break;
    case 3:
        OpenInfoWindow();
        break;
    case 4:
        if (!showTrails) {
            if (SpidOn) {
                SpidOn = 0;
                DrawMap();
                SpidOn = 1;
            }
        }
        showTrails = (showTrails == 0);
        break;
    case 5:
        GamePaused ^= 1;
        SetPause(GamePaused);
        break;
    case 6:
        if (GameSpeed == 3)
            GameSpeed = 0;
        else
            GameSpeed++;
        SetMenuEntries();
        switch (GameSpeed) {
        case 0:
            EditMessage("Game speed now slow.", 0xb4, 0, 1);
            return;
        case 1:
            EditMessage("Game speed now normal.", 0xb4, 0, 1);
            return;
        case 2:
            EditMessage("Game speed now fast.", 0xb4, 0, 1);
            return;
        case 3:
            EditMessage("Game speed now ultra.", 0xb4, 0, 1);
            return;
        }
        break;
    case 7:
        OptionStates[1] = !OptionStates[1];
        SetMenuEntries();
        if (OptionStates[1] == 0) {
            StopSong();
            return;
        }
        break;
    case 8:
        MysteryButton();
        return;
    case 9:
        OptionStates[2] = !OptionStates[2];
        SetMenuEntries();
        return;
    case 10:
        OptionStates[5] = !OptionStates[5];
        SetMenuEntries();
        return;
    case 11:
        OptionStates[0] = !OptionStates[0];
        SetMenuEntries();
        return;
    case 12:
        OptionStates[3] = !OptionStates[3];
        SetMenuEntries();
        return;
    case 13:
        OptionStates[4] = !OptionStates[4];
        SetMenuEntries();
        return;
    case 14:
        KillTimer(rootWnd, 0);
        SaveGame(1);
        SetTimer(rootWnd, 0, 0x11, lpTimerFunc);
        return;
    case 15:
        if (win_IsWinOpen(0x1900))
            YardToMap();
        if (!win_IsWinOpen(0))
            win_Open(0);
        BringWindowToTop(win_hwnd[0]);
        UpdateWindow(win_hwnd[0]);
        GotoMyAnt();
        break;
    }
}

void far DoBookMark(int index)
{
    if (GetAsyncKeyState(0x11) & 0x8000) {
        bookMark[index].object = MapPlane;
        bookMark[index].location = MapPnt;
        bookMark[index].y = MapMode;
        bookMark[index].flags = YardMode;

        win_SetButtonBitmaps(0x2218 + index, 0x38dd + index, 0x38ab + index);
        win_SetObjSelectedState(0x2218 + index, 0);
        win_SetButtonBitmaps(0x2313 + index, 0x38dd + index, 0x38ab + index);
        win_SetObjSelectedState(0x2313 + index, 0);

        EditMessage("Bookmark has been placed.", 0xb4, 0, 1);
        return;
    }

    if (bookMark[index].object == -1) {
        myBeginSound(1, 0, 0x7e);
        EditMessage("Bookmark has not been placed.", 0xb4, 0, 1);
        return;
    }

    if (!win_IsWinOpen(0))
        win_Open(0);
    BringWindowToTop(win_hwnd[0]);
    UpdateWindow(win_hwnd[0]);

    if (!MapMode && !bookMark[index].y)
        SetYardMode(bookMark[index].flags);
    else if (MapMode && !bookMark[index].y) {
        MapToYard();
        SetYardMode(bookMark[index].flags);
    } else {
        if (!MapMode && bookMark[index].y)
            YardToMap();
        SetMapModeAnt(bookMark[index].y);
    }

    GotoMapPoint(bookMark[index].object,
                 editWidth / 2 + bookMark[index].location.x,
                 editHeight / 2 + bookMark[index].location.y);

    if (!win_IsWinOpen(0))
        win_Open(0);
    BringWindowToTop(win_hwnd[0]);
    UpdateWindow(win_hwnd[0]);
}

void far ClearBookmarks(void)
{
    int i;

    for (i = 0; i < 7; i++) {
        bookMark[i].object = -1;
        bookMark[i].location.x = 0;
        bookMark[i].location.y = 0;
        bookMark[i].y = 0;
        bookMark[i].flags = 0;
        win_SetButtonBitmaps(0x2218 + i, 0x3899 + i, 0x3867 + i);
        win_SetObjSelectedState(0x2218 + i, 0);
        win_SetButtonBitmaps(0x2313 + i, 0x3899 + i, 0x3867 + i);
        win_SetObjSelectedState(0x2313 + i, 0);
    }
}

void far DrawRibbonMessage(void)
{
    MSClipStart(win_hwnd[34]);
    if (TickCount() > mapMessageRemoveTime) {
        editMessage = 0L;
        mapMessage = 0L;
        win_FillObjRect(0x221f, ConvColor(12));
    } else if (mapMessage != 0L) {
        font_SetFont(2);
        win_PrintfAtObj(0x221f, mapMessage);
        font_SetFont(0);
    } else {
        win_FillObjRect(0x221f, ConvColor(12));
    }
    MSClipEnd();
}

void far DoEvent(struct KeyEvent event)
{
    union { unsigned int code; unsigned char bytes[2]; } context;

    if (bHelp) {
        bHelp = 0;
        context.code = event.object & 0xff00;
        switch (context.code) {
        case 0x0000:
            WinHelp(rootWnd, helpFile, 1, 4UL);
            return;
        case 0x0100:
        case 0x1900:
            WinHelp(rootWnd, helpFile, 1, 0x0102UL);
            return;
        case 0x0500:
        case 0x1200:
        case 0x1300:
            break;
        case 0x1500:
        case 0x2200:
        case 0x2300:
            switch (event.object) {
            case 0x1503: case 0x1504: case 0x1505: case 0x1506:
            case 0x1507: case 0x1508: case 0x1509: case 0x150a:
            case 0x150b: case 0x150c: case 0x150d:
            case 0x2202: case 0x2203: case 0x2204: case 0x2205:
            case 0x2206: case 0x2207: case 0x2208: case 0x2209:
            case 0x220b: case 0x220c: case 0x220d:
            case 0x2302: case 0x2303: case 0x2304: case 0x2305: case 0x2308:
                WinHelp(rootWnd, helpFile, 1, (unsigned long)event.object);
                return;

            case 0x220e: case 0x220f:
                WinHelp(rootWnd, helpFile, 1, (unsigned long)(event.object - 3));
                return;
            case 0x2210: case 0x2211: case 0x2212: case 0x2213:
            case 0x2214: case 0x2215: case 0x2216: case 0x2217:
                WinHelp(rootWnd, helpFile, 1, userButtonHelpId[mapUserButton[event.object - 0x2210]]);
                return;
            case 0x2218: case 0x2219: case 0x221a: case 0x221b:
            case 0x221c: case 0x221d: case 0x221e:
            case 0x2313: case 0x2314: case 0x2315: case 0x2316:
            case 0x2317: case 0x2318: case 0x2319:
                WinHelp(rootWnd, helpFile, 1, 0xfd48UL);
                return;
            case 0x230b: case 0x230c: case 0x230d: case 0x230e:
            case 0x230f: case 0x2310: case 0x2311: case 0x2312:
                WinHelp(rootWnd, helpFile, 1, userButtonHelpId[yardUserButton[event.object - 0x230b]]);
                return;
            default:
                break;
            }
            break;
        default:
            return;
        }
        WinHelp(rootWnd, helpFile, 1, (unsigned long)context.code);
        return;
    }

    switch (event.object & 0xff00) {
    case 0x0000: ProcEditEvent((struct KeyEvent far *)&event); break;
    case 0x0100: ProcMapEvent((struct EditEvent far *)&event); break;
    case 0x0500: ProcInfoEvent((struct KeyEvent far *)&event); break;
    case 0x1200: ProcModeEvent((struct KeyEvent far *)&event); break;
    case 0x1300: ProcCasteEvent((struct KeyEvent far *)&event); break;
    case 0x1500: ProcHistoryEvent((struct HistEvent far *)&event); break;
    case 0x1900: ProcYardEvent((struct KeyEvent far *)&event); break;
    case 0x2200: ProcMapRibbonEvent((struct EditEvent far *)&event); break;
    case 0x2300: ProcYardRibbonEvent((struct KeyEvent far *)&event); break;
    }
}

int far HelpKeyDown(unsigned int window, int key, unsigned long keyData)
{
    unsigned int cursor;
    if (key == 0x70) {
        if (GetKeyState(0x10) & 0x8000) {
            bHelp = !bHelp;
            if (bHelp)
                SetCursor(hHelpCursor);
            else {
                cursor = GetClassWord(window, -12);
                SetCursor(cursor);
            }
        } else
            WinHelp(rootWnd, helpFile, 3, 0L);
        return 1;
    }
    if (key == 0x1b) {
        if (bHelp) {
            bHelp = 0;
            {
                cursor = GetClassWord(window, -12);
                SetCursor(cursor);
            }
            return 1;
        }
    }
    if (key == 0x2e) {
        bHelp = !bHelp;
        if (bHelp)
            SetCursor(hHelpCursor);
        else {
            cursor = GetClassWord(window, -12);
            SetCursor(cursor);
        }
    }
    return 0;
}

static int near cheatPosition = 0;
static int near cheatLength = 0;
static unsigned char near cheatBuffer[4];

static __inline void MoveCursor(int key)
{
    struct Point point;
    GetCursorPos(&point);
    switch (key) {
    case 0x25: point.x -= 8; break;
    case 0x26: point.y -= 8; break;
    case 0x27: point.x += 8; break;
    case 0x28: point.y += 8; break;
    }
    SetCursorPos(point.x, point.y);
}

void far DoKeyDown(int window, int key, unsigned long keyData)
{
    if (MyGetTopWindow(rootWnd) && !(keyData & 0x40000000L) &&
        (key == 0x2d || key == 0x20)) {
        struct KeyEvent event;
        struct Point point;
        struct MSG queued;
        int top, index;

        top = MyGetTopWindow(rootWnd);
        index = GetProp(top, "INDEX");
        if (index == -1)
            return;
        GetCursorPos(&point);
        ScreenToClient(top, &point);
        event.x = point.x;
        event.y = point.y;
        event.object = win_FindObject(index, &point);
        if (!(event.object & 0xff) && !bHelp)
            return;
        event.keyState =
            ((GetKeyState(0x2d) & 1) ? 0x80 : 0) |
            ((GetKeyState(0x14) & 1) ? 0x40 : 0) |
            ((GetKeyState(0x91) & 1) ? 0x10 : 0) |
            ((GetKeyState(0x90) & 1) ? 0x20 : 0) |
            ((GetKeyState(0x10) & 0x8000) ? 3 : 0) |
            ((GetKeyState(0x11) & 0x8000) ? 4 : 0);
        if ((key == 0x2d || key == 0x20) && (event.object & 0xff) && !bHelp) {
            struct WinButtonObject far *obj;

            obj = win_ObjAddr(event.object);
            if (obj->flags24 & 2) {
                if (obj->flags24 & 8) {
                    if (obj->flags24 & 0x20)
                        win_SetGroupSelectedObj(index, obj->groupType.bytes.groupLow, event.object);
                    else
                        win_SetObjSelectedState(event.object, !(obj->flags24 & 4));
                } else if (obj->flags25 & 8) {
                    WinPrintf("DoKeyDown: Flash(start)(%d)\n", (obj->flags24 & 4) >> 2);
                    win_SetObjSelectedState(event.object, !(obj->flags24 & 4));
                    WaitHundredths(5);
                    WinPrintf("DoKeyDown: Flash(almost done)(%d)\n", (obj->flags24 & 4) >> 2);
                    win_SetObjSelectedState(event.object, !(obj->flags24 & 4));
                    WinPrintf("DoKeyDown: Flash(done)(%d)\n", (obj->flags24 & 4) >> 2);
                }
            }
        }
        if (!(PeekMessage(&queued, 0, 0x100, 0x100, 1) &&
            (queued.wParam == 0x2d || queued.wParam == 0x20 || queued.wParam == 0x2e))) {
            event.state = ((key == 0x2d || key == 0x20) ? 0x200 : 0) |
            ((((GetKeyState(1) | GetKeyState(0x20) | GetKeyState(0x2d)) & 0x8000) ? 1 : 0) |
             (((GetKeyState(2) | GetKeyState(0x2e)) & 0x8000) ? 2 : 0)) |
            (key == 0x2e ? 0x800 : 0);
        } else {
            event.state = ((queued.wParam == 0x2d || queued.wParam == 0x20) ? 0x2000 : 0) |
                ((((GetKeyState(1) | GetKeyState(0x20) | GetKeyState(0x2d)) & 0x8000) ? 1 : 0) |
                 (((GetKeyState(2) | GetKeyState(0x2e)) & 0x8000) ? 2 : 0)) |
                (queued.wParam == 0x2e ? 0x4000 : 0);
        }
        mouse_state = (unsigned char)event.state;
        event.scanCode = MapVirtualKey(key, 2);
        event.keyCode = MapVirtualKey(key, 0);
        DoEvent(event);
        return;
    }
    if (HelpKeyDown(window, key, keyData))
        return;
    if (YellowCommandKey(key))
        return;
    if (key == 0x25 || key == 0x26 || key == 0x27 || key == 0x28) {
        MoveCursor(key);
    } else if (key == 13) {
        cheatPosition = 0;
        cheatLength = 0;
    } else if (key >= 'A' && key <= 'Z') {
        int i;

        if (GetAsyncKeyState(0x10) & 0x8000)
            cheatBuffer[cheatPosition++] = (_ctype[MapVirtualKey(key, 2) + 1] & 2) ? MapVirtualKey(key, 2) - 0x20 : MapVirtualKey(key, 2);
        else
            cheatBuffer[cheatPosition++] = (_ctype[MapVirtualKey(key, 2) + 1] & 1) ? MapVirtualKey(key, 2) + 0x20 : MapVirtualKey(key, 2);
        if (cheatPosition == 4)
            cheatPosition = 0;
        if (cheatLength < 4)
            cheatLength++;
        if (cheatLength == 4) {
            for (i = 0; Cheats[i][0]; i++)
                if ((unsigned char)~cheatBuffer[cheatPosition & 3] == Cheats[i][0] &&
                    (unsigned char)~cheatBuffer[(cheatPosition + 1) & 3] == Cheats[i][1] &&
                    (unsigned char)~cheatBuffer[(cheatPosition + 2) & 3] == Cheats[i][2] &&
                    (unsigned char)~cheatBuffer[(cheatPosition + 3) & 3] == Cheats[i][3])
                    break;
            if (Cheats[i][0])
                CheatKeys(i);
        }
    }
}

void far DoMouse(int window, int message, int keyFlags, int x, int y)
{
    extern int far lastProxObj;
    int windowHandle;
    struct WinButtonObject far *obj;
    struct Point pt;
    int object;
    struct KeyEvent event;

    if (window == rootWnd)
        return;
    if (MyGetTopWindow(rootWnd) != window && window != ribbonBarWnd)
        return;

    windowHandle = GetProp(window, "INDEX");
    if (windowHandle == -1)
        return;

    obj = win_WinAddr(windowHandle);
    if (message == 0x201 && (obj->flagsLo & 1)) {
        win_Close(windowHandle);
        return;
    }

    pt.x = x;
    pt.y = y;
    object = win_FindObject(windowHandle, &pt);
    if (!(object & 0xff) && !bHelp)
        return;

    obj = win_ObjAddr(object);
    event.keyState =
            ((GetKeyState(0x2d) & 1) ? 0x80 : 0) |
            ((GetKeyState(0x14) & 1) ? 0x40 : 0) |
            ((GetKeyState(0x91) & 1) ? 0x10 : 0) |
            ((GetKeyState(0x90) & 1) ? 0x20 : 0) |
            ((GetKeyState(0x10) & 0x8000) ? 3 : 0) |
            ((GetKeyState(0x11) & 0x8000) ? 4 : 0);

    if (!bHelp && message == 0x201 && !(GetAsyncKeyState(0x11) & 0x8000)) {
        if (obj->flags24 & 2) {
            if (obj->flags24 & 8) {
                if (obj->flags24 & 0x20) {
                    win_SetGroupSelectedObj(windowHandle, obj->groupType.bytes.groupLow, object);
                } else {
                    win_SetObjSelectedState(object, (obj->flags24 & 4) == 0);
                }
            } else if (obj->flags25 & 8) {
                WinPrintf("DoMouse: Flash(start)(%d)\n", (obj->flags24 & 4) >> 2);
                win_SetObjSelectedState(object, (obj->flags24 & 4) == 0);
                WaitHundredths(5);
                WinPrintf("DoMouse: Flash(almost done)(%d)\n", (obj->flags24 & 4) >> 2);
                win_SetObjSelectedState(object, (obj->flags24 & 4) == 0);
                WinPrintf("DoMouse: Flash(done)(%d)\n", (obj->flags24 & 4) >> 2);
            }
        }
    }
    if (obj->flags24 & 0x10) {
        if (((lastProxObj ^ object) & 0xff00) == 0 &&
            ((lastProxObj ^ object) & 0xff) != 0)
            _win_SetProxItem(object);
    }

    event.object = object;
    event.x = pt.x;
    event.y = pt.y;

    switch (message) {
    case 0x201:
    case 0x204: {
        event.state = (((GetKeyState(1) | GetKeyState(0x20) | GetKeyState(0x2d)) & 0x8000) ? 1 : 0) |
            (((GetKeyState(2) | GetKeyState(0x2e)) & 0x8000) ? 2 : 0) |
            (message == 0x201 ? 0x200 : 0x800);
        mouse_state = (unsigned char)event.state;
        goto sendEvent;
    }
    case 0x202:
    case 0x205: {
        event.state = (((GetKeyState(1) | GetKeyState(0x20) | GetKeyState(0x2d)) & 0x8000) ? 1 : 0) |
            (((GetKeyState(2) | GetKeyState(0x2e)) & 0x8000) ? 2 : 0) |
            (message == 0x202 ? 0x400 : 0x1000);
        mouse_state = (unsigned char)event.state;
        return;
    }
    case 0x203:
    case 0x206: {
        event.state = (((GetKeyState(1) | GetKeyState(0x20) | GetKeyState(0x2d)) & 0x8000) ? 1 : 0) |
            (((GetKeyState(2) | GetKeyState(0x2e)) & 0x8000) ? 2 : 0) |
            (message == 0x203 ? 0x2000 : 0x4000);
        mouse_state = (unsigned char)event.state;
        break;
    }
    default:
        return;
    }

    if (obj->groupType.bytes.type == 5 || obj->groupType.bytes.type == 0x11 || obj->groupType.bytes.type == 0xd)
        return;

sendEvent:
    DoEvent(event);
}

void DoNextWindow(int window)
{
    int nextWindow;

    if (window == 0)
        return;

    while ((nextWindow = GetNextWindow(window, 2)) != 0)
        window = nextWindow;

    while (GetWindow(window, 4) != 0 || !IsWindowVisible(window))
        window = GetNextWindow(window, 3);

    BringWindowToTop(window);
}

void far DoMenuEntry(int entry)
{
    struct MenuAction action;

    if (bHelp != 0) {
        bHelp = 0;
        ProcMenuHelp(entry);
        return;
    }

    action.entry = entry;
    ProcMenu(&action);
    if (fileWaitFlag == 0)
        return;

    switch (fileWaitFlag) {
    case 4:
        KillTimer(rootWnd, 0);
        if (LoadGame(0, 0) != 0) {
            SetMapPlane(MePlane);
            if (MePlane == 0)
                SetYardMode(YardMode);
            else if (!win_IsWinOpen(0x100))
                YardToMap();
            if (CenterEdit(MeLocX, MeLocY) != 0) {
                if (win_IsWinOpen(0x100)) {
                    MSClipStart(win_hwnd[1]);
                    EraseMapCursor();
                    DrawMapCursor();
                    MSClipEnd();
                }
                editForce = 1;
                UpdateEdit();
            }
            ClearBookmarks();
        } else if (CurGameType == -1 && NewGame(0) < 0) {
            CleanUp();
            goto menu_done;
        }
        SetTimer(rootWnd, 0, 0x11, lpTimerFunc);
        break;
    case 5:
        KillTimer(rootWnd, 0);
        SaveGame(1);
        SetTimer(rootWnd, 0, 0x11, lpTimerFunc);
        break;
    case 6:
        KillTimer(rootWnd, 0);
        SaveGame(0);
        SetTimer(rootWnd, 0, 0x11, lpTimerFunc);
        break;
    case 8:
        KillTimer(rootWnd, 0);
        if (MenuQuit() != 0) {
            CleanUp();
            goto menu_done;
        }
        SetTimer(rootWnd, 0, 0x11, lpTimerFunc);
        break;
    default:
        goto menu_done;
    }
menu_done:
    fileWaitFlag = 0;
}

void far AdjustWndMinMax(long lParam)
{
    extern int far editBuf;
    long maxBytes;
    struct {
        struct WinRect objRect, outerRect, clientRect;
    } bounds;
    int width, height;
    int initialHeight;
    int side;

    maxBytes = mem_Size(editBuf) + GlobalCompact(-1);
    maxBytes = ((maxBytes * 3L) >> 2);

    GetSystemMetrics(0x20);
    GetSystemMetrics(0x10);
    GetSystemMetrics(0x21);
    GetSystemMetrics(0x11);
    GetSystemMetrics(0xf);

    GetClientRect(rootWnd, &bounds.clientRect);
    GetWindowRect(win_hwnd[0], &bounds.outerRect);

    width = GetSystemMetrics(0x20);
    width <<= 1;
    width += bounds.clientRect.right;
    initialHeight = GetSystemMetrics(0x21) * 2 + bounds.clientRect.bottom;

    if ((displayType & 1) == 0 && (((long)width * initialHeight) >> 1) > maxBytes) {
        side = (int)sqrt((double)(maxBytes * 2));
        if (side > initialHeight || side > width) {
            if (initialHeight > width)
                height = (int)(maxBytes / (width >> 1));
            else {
                int near *pHeight = &initialHeight;
                height = *pHeight;
                width = (int)((maxBytes / initialHeight) * 2);
            }
        } else {
            width = height = side;
        }
    } else
        height = initialHeight;

    ((struct MinMaxInfo far *)lParam)->maxTrackSizeX = ((struct MinMaxInfo far *)lParam)->maxSizeX =
        bounds.outerRect.right - bounds.outerRect.left > width ? bounds.outerRect.right - bounds.outerRect.left : width;
    ((struct MinMaxInfo far *)lParam)->maxTrackSizeY = ((struct MinMaxInfo far *)lParam)->maxSizeY =
        bounds.outerRect.bottom - bounds.outerRect.top > height ? bounds.outerRect.bottom - bounds.outerRect.top : height;

    ((struct MinMaxInfo far *)lParam)->maxPositionX = -GetSystemMetrics(0x20);
    ((struct MinMaxInfo far *)lParam)->maxPositionY = -GetSystemMetrics(0x21);

    win_GetObjRect(0x13, &bounds.objRect);

    ((struct MinMaxInfo far *)lParam)->minTrackSizeX = (GetSystemMetrics(2) + GetSystemMetrics(0x20)) * 2 +
        bounds.objRect.right + bounds.objRect.bottom;
    ((struct MinMaxInfo far *)lParam)->minTrackSizeY = (GetSystemMetrics(3) + GetSystemMetrics(0x21)) * 2 +
        GetSystemMetrics(4) + bounds.objRect.bottom;
}

int far pascal __export MYENUMFUNC(int target, int unused, int window)
{
    if (window != target && IsWindowVisible(target))
        InvalidateRect(target, (void far *)0, 0);
    return 1;
}

void far RedrawWindows(int window)
{
    WindowProc procedure;

    procedure = MakeProcInstance((WindowProc)MYENUMFUNC, hInst);
    EnumChildWindows(rootWnd, procedure, (unsigned long)(unsigned int)window);
    FreeProcInstance(procedure);
    if (ribbonBarWnd != 0 && window != ribbonBarWnd)
        InvalidateRect(ribbonBarWnd, (void far *)0, 0);
}

static long near lastTick = -1L, frames = 0L, total = 0L;

void far DoDebugWin(void)
{
    if (lastTick != -1) {
        frames++;
        total += GetTickCount() - lastTick;
        if (frames % 5 == 0) {
            MSClipStart(win_hwnd[28]);
            font_SetFont(2);
            win_PrintfAtObj(0x1c03, "Ave Length: %lu Speed: %lu", total / frames, 60000L / (total / frames));
            font_SetFont(0);
            MSClipEnd();
        }
    }
    lastTick = GetTickCount();
}

void interrupt far NetBIOSPost(unsigned int segment,
                               unsigned int savedDS,
                               unsigned int savedDI,
                               unsigned int savedSI,
                               unsigned int savedBP,
                               unsigned int savedSP,
                               unsigned int offset)
{
    unsigned int slot;

    slot = ncbHead;
    ncbSegment[slot] = segment;
    ncbOffset[slot] = offset;
    ++ncbHead;
    if (ncbHead == 10)
        ncbHead = 0;
}

static int near processPostState = 1;

int far ProcessPost(int session)
{
    struct NCB completed;
    struct ProcessPostWork work;
    int returnStatus = 0;

    work.localNCB = (struct NCB far *)&completed;
    work.sendResult = 0;
    movedata(ncbSegment[ncbTail], ncbOffset[ncbTail], POST_SEG(work.localNCB),
             POST_OFF(work.localNCB), 0x40);
    ncbTail++;
    if (ncbTail == 10)
        ncbTail = 0;

    switch (completed.command) {
    case -111:
        switch (completed.commandComplete) {
        case 0:
            break;
        default:
            NbFinalStatus((struct NetbiosControlBlock far *)&completed);
            NbHangUp(completed.lsn);
            returnStatus = 1;
            goto processPostExit;
        }

        NbSend((unsigned char far *)&MapPlane, 2, completed.lsn);
        switch (MapPlane) {
        case 0:
        case 1:
            work.length = 0x1000;
            NbReceive(completed.lsn, MapA, &work.length);
            NbSend((unsigned char far *)&work.sendResult, 2, completed.lsn);
            work.length = 0x1000;
            NbReceive(completed.lsn,
                      (unsigned char far *)((unsigned long)MapA + 0x1000L),
                      &work.length);
            NbSend((unsigned char far *)&work.sendResult, 2, completed.lsn);
            work.length = 0x1000;
            NbReceive(completed.lsn, LifeA, &work.length);
            NbSend((unsigned char far *)&work.sendResult, 2, completed.lsn);
            work.length = 0x1000;
            NbReceive(completed.lsn,
                      (unsigned char far *)((unsigned long)LifeA + 0x1000L),
                      &work.length);
            break;
        case 2:
            work.length = 0x1000;
            NbReceive(completed.lsn, MapB, &work.length);
            NbSend((unsigned char far *)&work.sendResult, 2, completed.lsn);
            work.length = 0x1000;
            NbReceive(completed.lsn, LifeB, &work.length);
            break;
        case 3:
            work.length = 0x1000;
            NbReceive(completed.lsn, MapR, &work.length);
            NbSend((unsigned char far *)&work.sendResult, 2, completed.lsn);
            work.length = 0x1000;
            NbReceive(completed.lsn, LifeR, &work.length);
            break;
        }

        NbSend((unsigned char far *)&work.sendResult, 2, completed.lsn);
        work.length = DataBlockEnd - ForSaleState;
        NbReceive(completed.lsn, (unsigned char far *)ForSaleState,
                  &work.length);
        NbHangUp(completed.lsn);
        NbPostListen("CLIEANT", "SERVANT", 0x3c,
                     0, (void far *)NetBIOSPost);
        goto processPostExit;

    case -106:
        switch (completed.commandComplete) {
        case 10:
            processPostState = 1;
            goto processPostExit;
        case 0:
        case 5:
            NbPostReceiveAny((unsigned char)session,
                             (unsigned char far *)theNetBiosBuffer,
                             0x2000, (unsigned long)NetBIOSPost);
            goto processPostExit;
        default:
            NbFinalStatus((struct NetbiosControlBlock far *)&completed);
            returnStatus = 1;
            goto processPostExit;
        }
    }

processPostExit:
    return returnStatus;
}

int far NetworkSend(void)
{
    char retcode;
    int cmd;
    int result;
    int firstResult;

    retcode = NbCall("SERVANT", "CLIEANT", 0x1e, 0x1e);
    if (retcode != 0) {
        cmd = 2;
        NbReceive(retcode, &firstResult, &cmd);
        switch (firstResult) {
        case 0:
        case 1:
            NbSend(MapA, 0x1000, retcode);
            cmd = 2;
            NbReceive(retcode, &result, &cmd);
            NbSend((unsigned char far *)((unsigned long)MapA + 0x1000L), 0x1000, retcode);
            cmd = 2;
            NbReceive(retcode, &result, &cmd);
            NbSend((unsigned char far *)((unsigned long)LifeA + 0x1000L), 0x1000, retcode);
            cmd = 2;
            NbReceive(retcode, &result, &cmd);
            NbSend(LifeA, 0x1000, retcode);
            break;

        case 2:
            NbSend(MapB, 0x1000, retcode);
            cmd = 2;
            NbReceive(retcode, &result, &cmd);
            NbSend(LifeB, 0x1000, retcode);
            break;

        case 3:
            NbSend(MapR, 0x1000, retcode);
            cmd = 2;
            NbReceive(retcode, &result, &cmd);
            NbSend(LifeR, 0x1000, retcode);
            break;
        }
        cmd = 2;
        NbReceive(retcode, &result, &cmd);
        NbSend(ForSaleState, DataBlockEnd - ForSaleState, retcode);
        return NbHangUp(retcode);
    }
}

static long near updateStamp = 0;
static int near yardDrawPending = 0, editDrawPending = 0;

void far UpdateWindows(void)
{
    if (GameSpeed == 0 || GameSpeed == 1 ||
        (GameSpeed == 2 && !(UDcntr & 1)) ||
        (GameSpeed == 3 && !(UDcntr & 3))) {
        if (win_IsWinOpen(0x100)) {
            if (UDMapFlip < 0 || win_IsWinInFront(0x100) || GameSpeed == 3) {
                DrawMap();
                UDMapFlip = 0;
            } else {
                if ((UDMapFlip & 1) == 1)
                    DrawMap();
                else
                    DrawMapData();
                UDMapFlip ^= 1;
            }
        } else
            DrawMapData();
        if (win_IsWinOpen(0x1900)) {
            if (!WaitedEnough(&updateStamp, 0x48) && YardMode >= 2) {
                DrawYardData();
                if (YardMode > 1)
                    UpdateYardMessage();
            } else if (win_IsWinInFront(0x1900) || (yardDrawPending & 1) == 1) {
                UpdateYard();
                yardDrawPending = 0;
            } else {
                DrawYardData();
                yardDrawPending ^= 1;
            }
        }
        if (win_IsWinOpen(0)) {
            if (win_IsWinInFront(0) || (editDrawPending & 1) == 1) {
                UpdateEdit();
                editDrawPending = 0;
            } else
                editDrawPending ^= 1;
        }
        if (win_IsWinOpen(0x2200))
            DrawRibbonMessage();
    }
    UDcntr = (UDcntr + 1) & 0x3f;
}

static int near timerCallCount = 0;
static long near redrawCount = 0;
static int near simulating = 0;

void far pascal __export MYTIMERFUNC(int window, int message, int timerId,
                            unsigned int lowTime, unsigned int highTime)
{
    struct MSG timerMessage;
    register int innerCount;
    register int outerCount;

    outerCount = 0;
    innerCount = 0;
    if (mainRootWnd == 0)
        return;

    if (IsIconic(mainRootWnd)) {
        if (GamePaused) {
            if (GetClassWord(mainRootWnd, -14) !=
                LoadIcon(hInst, "SimAnt")) {
                SetClassWord(mainRootWnd, -14, LoadIcon(hInst, "SimAnt"));
                InvalidateRect(mainRootWnd, 0, 0);
            }
        } else if (IsGameOver) {
            if (BlackWon) {
                if (GetClassWord(mainRootWnd, -14) !=
                    LoadIcon(hInst, "BlackWin")) {
                    SetClassWord(mainRootWnd, -14,
                                 LoadIcon(hInst, "BlackWin"));
                    InvalidateRect(mainRootWnd, 0, 0);
                }
            } else {
                if (GetClassWord(mainRootWnd, -14) !=
                    LoadIcon(hInst, "RedWin")) {
                    SetClassWord(mainRootWnd, -14,
                                 LoadIcon(hInst, "RedWin"));
                    InvalidateRect(mainRootWnd, 0, 0);
                }
            }
        } else {
            char statusText[8];
            sprintf(statusText, "Ant%d", SRand1(7));
            if (GetClassWord(mainRootWnd, -14) !=
                LoadIcon(hInst, statusText)) {
                SetClassWord(mainRootWnd, -14, LoadIcon(hInst, statusText));
                InvalidateRect(mainRootWnd, 0, 1);
            }
        }
    }

    ++timerCallCount;
    for (;;) {
        ++gameCycles;
        if (SimAntClientFlag) {
            if (ncbHead != ncbTail) {
                ProcessPost((int)SimAntClientNum);
                if (!IsIconic(mainRootWnd) && (activeAppFlag || (!(redrawCount & 3) && !activeAppFlag)))
                    UpdateWindows();
                ++redrawCount;
            }
        } else if (!GamePaused || (MeMoveMe && CurGameTool < 10)) {
            if ((SpeedDelayVals[GameSpeed] == -1 || SpeedDelayVals[GameSpeed] == 0 || timerCallCount >= SpeedDelayVals[GameSpeed]) && !simulating) {
                simulating = 1;
                timerCallCount = 0;
                DoAntSim();
                myServiceSong();
                simulating = 0;
                if (SimAntServerFlag)
                    NetworkSend();
                if (mainRootWnd && !IsIconic(mainRootWnd) &&
                    (activeAppFlag || (!(redrawCount & 7) && !activeAppFlag)))
                    UpdateWindows();
                ++redrawCount;
            }
        }
        if (mainRootWnd && !IsIconic(mainRootWnd) && activeAppFlag) {
            if (win_IsWinOpen(0x2200))
                DrawRibbonMessage();
            UpdateYardMessage();
        }

        while (PeekMessage(&timerMessage, 0, 0x113, 0x113, 3)) {
            ++timerCallCount;
            ++innerCount;
        }
        ++outerCount;
        myServiceSong();
        if (!mainRootWnd)
            break;
        if (innerCount >= 2 && (outerCount >= 3 || innerCount >= 3))
            break;
        if (GetAsyncKeyState(1) & 1)
            break;
    }
}

void far LoadFancyCursor(void)
{
    magCursor = LoadCursor(hInst, "MagCursor");
    rockCursor = LoadCursor(hInst, "RockCursor");
    digCursor = LoadCursor(hInst, "DigCursor");
    antCursor = LoadCursor(hInst, "AntCursor");
    foodCursor = LoadCursor(hInst, "FoodCursor");
    dropCursor = LoadCursor(hInst, "DropCursor");
    sprayCursor = LoadCursor(hInst, "SprayCursor");
}

int far SetFancyCursor(int window, int button)
{
    if ((window == win_hwnd[0] && win_IsWinInFront(0)) ||
        (window == win_hwnd[1] && win_IsWinInFront(0x100) && (GetAsyncKeyState(0x10) & 0x8000))) {
        if (button == 1 && CurGameType == 3) {
            switch (CurExpTool) {
            case 0:
                SetCursor(magCursor);
                break;
            case 1:
                SetCursor(rockCursor);
                break;
            case 2:
                SetCursor(digCursor);
                break;
            case 3:
                SetCursor(antCursor);
                break;
            case 4:
                SetCursor(foodCursor);
                break;
            case 5:
                SetCursor(dropCursor);
                break;
            case 6:
                SetCursor(sprayCursor);
                break;
            }
            return 1;
        }
    }
    return 0;
}

static unsigned near lastActiveChild = 0;
static int near savedMusic = 0, savedEffects = 0;
static int near submenuWindow[8] = { -1, 0xc00, 0xf00, 0x1000, 0x1100, 0xd00, 0xe00, -1 };
static int near savedCursor = 0;

static __inline void OpenSubMenu(int i, struct WRect far *objectRect)
{
    struct Point menuPoint;
    openSub = submenuWindow[i];
    win_GetObjRect(0x902 + i, objectRect);
    menuPoint.x = objectRect->right;
    menuPoint.y = objectRect->top;
    ClientToScreen(win_hwnd[9], &menuPoint);
    ScreenToClient(rootWnd, &menuPoint);
    win_Open(openSub, menuPoint.x, menuPoint.y);
}

long far pascal __export MAINWNDPROC(unsigned hwnd, unsigned message,
                            unsigned wParam, long lParam)
{
    extern int far effectsOnFlag;
    extern int far songsOnFlag;
    extern int far lastProxObj;
    extern int far editBuf;
    struct WPaintInfo paintInfo;
    struct { struct WRect clientRect, resizeRect; } area;
    struct WRect objectRect;
    struct Point point;
    char windowText[128];
    char classText[128];
    char captionText[128];
    unsigned dc;
    unsigned child;
    int topWindow;
    int result;
    int realized;
    int i;

    switch (message) {
    default:
        if (message == wSoundBlasterMsg) {
            SoundBlasterMessage(wParam, lParam);
            break;
        }
        goto forward;

    case 0x0111:
        if ((wParam & 0xff00) == 0xfd00) {
            if ((wParam & 0x00f0) == 0x00a0) {
                topWindow = MyGetTopWindow(rootWnd);
                if (topWindow != 0) {
                    switch (wParam & 0x00ff) {
                    case 0x00a0:
                        SendMessage(topWindow, 0x0010, 0, 0L);
                        break;
                    case 0x00a1:
                        SendMessage(topWindow, 0x0112, 0xf100, 0L);
                        break;
                    case 0x00a2:
                        DoNextWindow(topWindow);
                        break;
                    case 0x00a3:
                        SendMessage(topWindow, 0x0112, 0xf010, 0L);
                        break;
                    case 0x00a4:
                        if (topWindow == win_hwnd[0])
                            SendMessage(topWindow, 0x0112, 0xf000, 0L);
                        break;
                    case 0x00a5:
                        if (topWindow == win_hwnd[0]) {
                            if (IsZoomed(topWindow))
                                ShowWindow(topWindow, 1);
                            else
                                ShowWindow(topWindow, 3);
                        }
                        break;
                    case 0x00a6:
                        DoEditScroll(win_hwnd[0], 0x0115, 0, 0L);
                        while (GetAsyncKeyState(0x11) & 0x8000) {
                            if (!(GetAsyncKeyState(0x26) & 0x8000))
                                break;
                            DoEditScroll(win_hwnd[0], 0x0115, 0, 0L);
                        }
                        break;
                    case 0x00a7:
                        DoEditScroll(win_hwnd[0], 0x0115, 1, 0L);
                        while (GetAsyncKeyState(0x11) & 0x8000) {
                            if (!(GetAsyncKeyState(0x28) & 0x8000))
                                break;
                            DoEditScroll(win_hwnd[0], 0x0115, 1, 0L);
                        }
                        break;
                    case 0x00a8:
                        DoEditScroll(win_hwnd[0], 0x0114, 0, 0L);
                        while ((GetAsyncKeyState(0x11) & 0x8000) &&
                               (GetAsyncKeyState(0x25) & 0x8000)) {
                            DoEditScroll(win_hwnd[0], 0x0114, 0, 0L);
                        }
                        break;
                    case 0x00a9:
                        DoEditScroll(win_hwnd[0], 0x0114, 1, 0L);
                        while ((GetAsyncKeyState(0x11) & 0x8000) &&
                               (GetAsyncKeyState(0x27) & 0x8000)) {
                            DoEditScroll(win_hwnd[0], 0x0114, 1, 0L);
                        }
                        break;
                    case 0x00aa:
                        break;
                    case 0x00ab:
                        MessageBox(rootWnd, versionStr,
                                   "SimAnt For Windows", 0);
                        break;
                    case 0x00ac:
                        if (GetCapture()) {
                            result = GetProp(GetCapture(), "INDEX");
                            sprintf(captionText, "Window %#x has the capture.\nDo capture debug?\n", result);
                            if (MessageBox(rootWnd, captionText, "SimAnt Capture", 0x1024)) {
                                ReleaseCapture();
                                win_Close(result);
                            }
                        } else
                            MessageBox(rootWnd, "No windows has the capture.", "SimAnt Capture", 0);
                        break;
                    }
                }
            } else {
                DoMenuEntry(wParam);
            }
            return 1L;
        } else if ((wParam & 0xff00) == 0xf900) {
            popUpMenuId = (unsigned char)wParam;
            return 1L;
        }
        return DefWindowProc(hwnd, message, wParam, lParam);

    case 0x000f:
        if (hwnd == ribbonBarWnd)
            if (!win_handles[34])
                if (!win_handles[35]) {
                    unsigned long textExtent;
                    dc = BeginPaint(hwnd, &paintInfo);
                    textExtent = GetTextExtent(dc, "This is the ribbon bar.", 0x17);
                    GetClientRect(hwnd, &area.clientRect);
                    FillRect(dc, &area.clientRect, GetStockObject(2));
                    TextOut(dc,
                            (area.clientRect.right - (int)(textExtent & 0xffff)) / 2,
                            (area.clientRect.bottom - (int)(textExtent >> 16)) / 2,
                            "This is the ribbon bar.", 0x17);
                    EndPaint(hwnd, &paintInfo);
                    break;
                }
        if (GetProp(hwnd, "INDEX") == 0xffff)
            goto forward;
        if (rootWnd == 0)
            goto forward;
        return PaintStuff(hwnd, message, wParam, (unsigned long)lParam, 0L);

    case 0x0011:
        KillTimer(rootWnd, 0);
        if (MenuQuit()) {
            CleanUp();
            return 1L;
        }
        SetTimer(rootWnd, 0, 0x11, lpTimerFunc);
        break;

    case 0x0010:
        UpdateEditIfBufInvalid();
        if (hwnd == mainRootWnd) {
            if (rootWnd) {
                KillTimer(rootWnd, 0);
                if (MenuQuit()) {
                    CleanUp();
                    return 1L;
                }
                SetTimer(rootWnd, 0, 0x11, lpTimerFunc);
                break;
            }
            return DefWindowProc(hwnd, message, wParam, lParam);
        } else {
            if (hwnd == rootWnd || hwnd == ribbonBarWnd || GetProp(hwnd,"INDEX") == 0xffff)
                return DefWindowProc(hwnd, message, wParam, lParam);
            win_Close(GetProp(hwnd,"INDEX"));
            return 1L;
        }
    case 0x0021:
        if (hwnd == rootWnd || hwnd == ribbonBarWnd ||
            hwnd == mainRootWnd || hwnd == lastActiveChild ||
            (unsigned)(lParam >> 16) != 0x0201)
            return DefWindowProc(hwnd, message, wParam, lParam);
        topWindow = MyGetTopWindow(rootWnd);
        child = GetProp(topWindow, "INDEX");
        if (child != 0xffff) {
            if ((((unsigned char far *)win_WinAddr(child))[0x1c] & 0x40) == 0) {
                BringWindowToTop(hwnd);
                SendMessage(hwnd, 0x86, 1, 0L);
                return 2L;
            }
        }
        return 3L;

    case 0x0200: {
        struct WinButtonObject far *obj;
        int object, index;
        struct Point screenPoint;
        if (!rootWnd)
            return 0L;
        if (hwnd == rootWnd)
            return 0L;
        point.x = (int)lParam;
        screenPoint.x = point.x;
        point.y = (int)(lParam >> 16);
        screenPoint.y = point.y;
        ClientToScreen(hwnd, &screenPoint);
        child = WindowFromPoint(screenPoint);
        index = GetProp(child, "INDEX");
        if (index == -1)
            object = 0;
        else {
            ClientToScreen(hwnd, &point);
            ScreenToClient(child, &point);
            object = win_FindObject(index, &point);
        }
        if (object & 0xff) {
            obj = win_ObjAddr(object);
            if (openSub != -1 && win_hwnd[openSub >> 8] == child) {
                if (obj->flags24 & 0x10)
                    if (lastSubState != object) {
                        MSClipStart(win_hwnd[object >> 8]);
                        if (lastSubState != -1)
                            win_ObjInv(lastSubState);
                        if (object != -1)
                            win_ObjInv(object);
                        MSClipEnd();
                        lastSubState = object;
                    }
            } else if (obj->flags24 & 0x10) {
                if (!((lastProxObj ^ object) & 0xff00))
                    if ((lastProxObj ^ object) & 0xff)
                        _win_SetProxItem(object);
            }
        }
        if (child != win_hwnd[9])
            return 0L;
        i = (win_GetProxEvent() & 255) - 2;
        if (submenuWindow[i] == openSub)
            return 0L;
        if (i < 0)
            return 0L;
        if (i > 7)
            return 0L;
        if (openSub != -1) {
            MyReleaseCapture();
            win_Close(openSub);
            openSub = -1;
            UpdateAllWindows();
        }
        if (submenuWindow[i] != -1) {
            if (submenuWindow[i] != openSub) {
                OpenSubMenu(i, &objectRect);
                MySetCapture(win_hwnd[openSub >> 8]);
                lastSubState = -1;
            } else
                MySetCapture(win_hwnd[9]);
        } else
            MySetCapture(win_hwnd[9]);
        return 0L;
    }

    case 0x0003:
        UpdateEditIfBufInvalid();
        return DefWindowProc(hwnd, message, wParam, lParam);

    case 0x0005:
        UpdateEditIfBufInvalid();
        if (hwnd == win_hwnd[0] && (wParam == 2 || wParam == 0)) {
            struct WBucket far *win;
            int width, height;
            unsigned oldCursor;

            oldCursor = SetCursor(LoadCursor(0, MAKEINTRESOURCE(0x7f02)));
            if (win_IsWinOpen(0x100)) {
                MSClipStart(win_hwnd[1]);
                EraseMapCursor();
                MSClipEnd();
            }
            if (editBuf != 0) {
                mem_Free(editBuf);
                editBuf = 0;
            }
            win_LockWin(0);
            win = (struct WBucket far *)win_WinAddr(0);
            width = (int)lParam;
            height = (int)(lParam >> 16) + 0x12;
            win->rects[0]->right += win->outerRight - win->innerRight + width;
            win->rects[0]->bottom += win->outerBottom - win->innerBottom + height;
            win->innerRight = win->outerRight + width;
            win->innerBottom = win->outerBottom + height;
            win_Recalc(0);
            win_UnlockWin(0);
            UpdateEdit();
            win_GetObjRect(4, &objectRect);
            WinPrintf("WM_SIZE: newWidth(%d) newHeight(%d) editWidth(%d) editHeight(%d) rectWidth(%d) rectHeight(%d)\n", width,
                      height, editWidth, editHeight, objectRect.right, objectRect.bottom);
            if (win_IsWinOpen(0x100)) {
                MSClipStart(win_hwnd[1]);
                DrawMapCursor();
                MSClipEnd();
            }
            SetCursor(oldCursor);
        } else if (hwnd == mainRootWnd) {
            int ribbonHeight;
            if (ribbonBarWnd != 0) {
                GetClientRect(ribbonBarWnd, &objectRect);
                ribbonHeight = objectRect.bottom - objectRect.top;
            } else {
                ribbonHeight = 0;
            }
            if (rootWnd != 0) {
                SetWindowPos(rootWnd, 0, 0, 0, (int)lParam,
                             (int)(lParam >> 16) - ribbonHeight, 6);
                screenWidth = (int)lParam;
                screenHeight = (int)(lParam >> 16) - ribbonHeight;
            }
            if (ribbonBarWnd != 0) {
                SetWindowPos(ribbonBarWnd, 0, 0, 0, (int)lParam, ribbonHeight, 6);
                InvalidateRect(ribbonBarWnd, 0, 1);
                UpdateWindow(ribbonBarWnd);
            }
        } else if (hwnd == rootWnd && win_hwnd[0] != 0 &&
                   IsZoomed(win_hwnd[0])) {
            if ((unsigned char)GetVersion() == 0xa3)
                ShowWindow(win_hwnd[0], 3);
            else
                SetWindowPos(win_hwnd[0], 0, 0, 0,
                             GetSystemMetrics(0x20) * 2 + (int)lParam,
                             GetSystemMetrics(0x21) * 2 + (int)(lParam >> 16), 6);
        }
        return DefWindowProc(hwnd, message, wParam, lParam);

    case 0x001c:
        if (!rootWnd)
            goto forward;
        if (wParam != 0) {
            WinPrintf("ActivateApplication(START)\n");
            SetUpPalette(1);
            activeAppFlag = 1;
            if (lastActiveChild || (lastActiveChild = MyGetTopWindow(rootWnd)))
                SendMessage(lastActiveChild, 0x0086, 1, 0L);
            OptionStates[1] = savedMusic;
            OptionStates[2] = savedEffects;
            songsOnFlag = savedMusic;
            effectsOnFlag = savedEffects;
            if (paletteFlag)
                RedrawWindows(0);
            SetFocus(rootWnd);
            if (captureWnd)
                if (mainRootWnd)
                    if (IsWindowVisible(captureWnd)) {
                        if (!IsIconic(mainRootWnd)) {
                            SetCapture(captureWnd);
                            WinPrintf("ActivateApplication(CAPTURE)(%#x)\n", GetProp(captureWnd, "INDEX"));
                        }
                        BringWindowToTop(captureWnd);
                    }
            win_FlushEvents();
            KillTimer(rootWnd, 0);
            if (lpTimerFunc != 0L)
                SetTimer(rootWnd, 0, 0x11, lpTimerFunc);
            if (savedCursor != 0)
                SetCursor(savedCursor);
            WinPrintf("ActivateApplication(READY)\n");
        } else {
            WinPrintf("DeActivateApplication(START)\n");
            result = LoadCursor(0, MAKEINTRESOURCE(0x7f02));
            savedCursor = SetCursor(result);
            KillTimer(rootWnd, 0);
            if (lpTimerFunc != 0L)
                SetTimer(rootWnd, 0, 0xaa, lpTimerFunc);
            if (captureWnd != 0) {
                ReleaseCapture();
                WinPrintf("DeActivateApplication(RELEASECAPTURE)\n");
            }
            SetUpPalette(0);
            StopSong();
            if (activeAppFlag != 0) {
                savedMusic = OptionStates[1];
                savedEffects = OptionStates[2];
                songsOnFlag = OptionStates[1] = 0;
                effectsOnFlag = OptionStates[2] = 0;
            }
            if (lastActiveChild != 0)
                SendMessage(lastActiveChild, 0x0086, 0, 0L);
            activeAppFlag = 0;
            WinPrintf("DeActivateApplication(READY)\n");
        }
        return DefWindowProc(hwnd, message, wParam, lParam);

    case 0x0020:
        if (bHelp) {
            SetCursor(hHelpCursor);
            goto done;
        }
        if (!SetFancyCursor(wParam, (int)lParam))
            return DefWindowProc(hwnd, message, wParam, lParam);
        goto done;

    case 0x0022:
        if (hwnd != rootWnd && hwnd != ribbonBarWnd &&
            hwnd != mainRootWnd) {
            if (lastActiveChild != 0)
                SendMessage(lastActiveChild, 0x0086, 0, 0L);
            SendMessage(hwnd, 0x0086, 1, 0L);
            lastActiveChild = hwnd;
            return 0L;
        }
        return DefWindowProc(hwnd, message, wParam, lParam);

    case 0x0024:
        if (hwnd == win_hwnd[0]) {
            AdjustWndMinMax(lParam);
        } else if (hwnd == mainRootWnd) {
            struct MinMaxInfo far *minmax;
            minmax = (struct MinMaxInfo far *)lParam;
            minmax->minTrackSizeY = 100;
            minmax->minTrackSizeX = 100;
        } else
            return DefWindowProc(hwnd, message, wParam, lParam);
        return 0L;

    case 0x0086:
        UpdateEditIfBufInvalid();
        if (!activeAppFlag)
            return 1L;
        if (wParam) {
            if (hwnd == win_hwnd[0]) {
                if (win_IsWinOpen(0x2300)) {
                    win_Swap(0x2300, 0x2200);
                    UpdateWindow(win_hwnd[34]);
                    DrawMapData();
                }
            } else if (hwnd == win_hwnd[25] &&
                       win_IsWinOpen(0x2200)) {
                win_Swap(0x2200, 0x2300);
                UpdateLayQueenModeDisplay();
                UpdateWindow(win_hwnd[35]);
                DrawYardData();
            }
        }
        return DefWindowProc(hwnd, message, wParam, lParam);

    case 0x00a4:
    case 0x0204:
        bHelp = !bHelp;
        if (bHelp)
            SetCursor(hHelpCursor);
        else
            SetCursor(GetClassWord(hwnd, -12));
        goto done;

    case 0x0100:
        if (rootWnd)
            DoKeyDown(hwnd, wParam, lParam);
        goto forward;

    case 0x0112: {
        long forwardedResult;
        if (hwnd == mainRootWnd) {
            switch (wParam & 0xfff0) {
            case 0xf020:
                if (captureWnd)
                    ReleaseCapture();
                break;
            case 0xf060:
                KillTimer(rootWnd, 0);
                if (MenuQuit())
                    CleanUp();
                else
                    SetTimer(rootWnd, 0, 0x11, lpTimerFunc);
                return 1L;
            }
        } else if ((wParam & 0xfff0) == 0xf040) {
            DoNextWindow(MyGetTopWindow(rootWnd));
            return 1L;
        } else if (hwnd == win_hwnd[25])
            if ((wParam & 0xfff0) == 0xf060)
                YardToMap();

        KillTimer(rootWnd, 0);
        forwardedResult = DefWindowProc(hwnd, message, wParam, lParam);
        if (lpTimerFunc != 0L)
            SetTimer(rootWnd, 0, 0x11, lpTimerFunc);
        if (hwnd == mainRootWnd) {
            switch (wParam & 0xfff0) {
            case 0xf120:
                if (!captureWnd)
                    break;
                SetCapture(captureWnd);
                GetClientRect(rootWnd, &objectRect);
                GetClientRect(captureWnd, &area.resizeRect);
                SetWindowPos(captureWnd, 0,
                             (area.resizeRect.left - area.resizeRect.right) / 2 +
                             (objectRect.right - objectRect.left) / 2,
                             (area.resizeRect.top - area.resizeRect.bottom) / 2 +
                             (objectRect.bottom - objectRect.top) / 2,
                             0, 0, 5);
                break;
            }
        }
        return forwardedResult;
    }

    case 0x0113:
        MYTIMERFUNC(hwnd, message, 0, 0, 0);
        goto done;

    case 0x0114:
    case 0x0115:
        if (hwnd == win_hwnd[0]) {
            DoEditScroll(hwnd, message, wParam, lParam);
            if (wParam == 0 || wParam == 1)
                while (GetAsyncKeyState(1) & 0x8000) {
                    DoEditScroll(hwnd, message, wParam, lParam);
                }
            goto done;
        }
        return DefWindowProc(hwnd, message, wParam, lParam);

    case 0x0201:
    case 0x0202:
    case 0x0203:
    case 0x0205:
        if (rootWnd)
            DoMouse(hwnd, message, wParam, (int)lParam, (int)(lParam >> 16));
        goto forward;

    case 0x0311:
        GetWindowText(hwnd, windowText, 0x80);
        WinPrintf("WM_PALETTECHANGED(called)(%s)\n", windowText);
        GetWindowText(wParam, classText, 0x80);
        WinPrintf("WM_PALETTECHANGED(calling)(%s)\n", classText);
        if (hwnd == wParam) {
            WinPrintf("WM_PALETTECHANGED(same window)\n");
            return 0L;
        }
        if (!activeAppFlag) {
            RedrawWindows(0);
            return 0L;
        }
    case 0x030f: {
        unsigned oldPalette;
        if (paletteH) {
            dc = GetDC(hwnd);
            oldPalette = SelectPalette(dc, paletteH, 0);
            realized = RealizePalette(dc);
            SelectPalette(dc, oldPalette, 0);
            ReleaseDC(hwnd, dc);
            if (realized > 0) {
                WinPrintf("WM_PALETTECHANGED/WM_QUERYNEWPALETTE(Invalidate)\n");
                RedrawWindows(0);
            }
            return realized;
        }
        return DefWindowProc(hwnd, message, wParam, lParam);
    }

    case 0x0041:
        if ((unsigned)wParam > 0x4000u) {
            if (GetFreeSpace(0) < 50000UL)
                PopMsg("Memory is very low.");
        }
        return DefWindowProc(hwnd, message, wParam, lParam);

    case 0x03bd:
        MciMessage(wParam, lParam);
done:
        return 0L;
    }
    return 0L;
forward:
    return DefWindowProc(hwnd, message, wParam, lParam);
}

int far InitInstance(int hInstance, int cmdShow)
{
    struct Rect rect1, rect2;
    int hwnd;

    hInst = hInstance;

    hwnd = CreateWindow("AntRoot", "SimAnt", 0x02cf0000L,
        GetSystemMetrics(0) / 100,
        GetSystemMetrics(1) / 100,
        (int)((long)GetSystemMetrics(0) * 98 / 100),
        (int)((long)GetSystemMetrics(1) * 90 / 100) - GetSystemMetrics(12),
        0, 0, hInstance, 0);

    if (hwnd == 0)
        return 0;

    SetProp(hwnd, "INDEX", -1);
    mainRootWnd = hwnd;
    ShowWindow(hwnd, cmdShow | 3);
    UpdateWindow(hwnd);

    GetClientRect(hwnd, &rect1);
    screenWidth = rect1.right;
    screenHeight = rect1.bottom;

    GetClientRect(mainRootWnd, &rect2);

    ribbonBarWnd = CreateWindow("RibbonWindow", "SimAnt Ribbon Bar", 0x52000000L,
        0, 0, rect2.right, 0,
        mainRootWnd, 0, hInstance, 0);

    rootWnd = CreateWindow("AntRoot", "SimAnt Root Window", 0x52000000L,
        0, 0, rect2.right, rect2.bottom,
        mainRootWnd, 0, hInstance, 0);

    UpdateWindow(ribbonBarWnd);
    UpdateWindow(rootWnd);

    return 1;
}

int far InitApplication(int hInstance)
{
    struct WndClass wcRoot, wcGeneric, wcRibbon;

    wcRoot.style = 0;
    wcRoot.lpfnWndProc = MAINWNDPROC;
    wcRoot.cbClsExtra = 0;
    wcRoot.cbWndExtra = 0;
    wcRoot.hInstance = hInstance;
    wcRoot.hIcon = LoadIcon(hInstance, "SimAnt");
    wcRoot.hCursor = LoadCursor(0, MAKEINTRESOURCE(0x7f00));
    wcRoot.hbrBackground = 0xd;
    wcRoot.lpszMenuName = 0;
    wcRoot.lpszClassName = "AntRoot";

    wcGeneric.style = 0x1008;
    wcGeneric.lpfnWndProc = MAINWNDPROC;
    wcGeneric.cbClsExtra = 0;
    wcGeneric.cbWndExtra = 0;
    wcGeneric.hInstance = hInstance;
    wcGeneric.hIcon = LoadIcon(0, MAKEINTRESOURCE(0x7f00));
    wcGeneric.hCursor = LoadCursor(0, MAKEINTRESOURCE(0x7f00));
    wcGeneric.hbrBackground = 6;
    wcGeneric.lpszMenuName = 0;
    wcGeneric.lpszClassName = "GenericWindow";

    wcRibbon.style = 0x1008;
    wcRibbon.lpfnWndProc = MAINWNDPROC;
    wcRibbon.cbClsExtra = 0;
    wcRibbon.cbWndExtra = 0;
    wcRibbon.hInstance = hInstance;
    wcRibbon.hIcon = LoadIcon(0, MAKEINTRESOURCE(0x7f00));
    wcRibbon.hCursor = LoadCursor(0, MAKEINTRESOURCE(0x7f00));
    wcRibbon.hbrBackground = GetStockObject(1);
    wcRibbon.lpszMenuName = 0;
    wcRibbon.lpszClassName = "RibbonWindow";

    return RegisterClass(&wcRibbon) | RegisterClass(&wcGeneric) | RegisterClass(&wcRoot);
}

void far PatchColorArrays(void)
{
    unsigned char table[16] = {15, 11, 2, 9, 14, 5, 4, 12, 2, 10, 7, 3, 6, 8, 7, 0};
    int i;

    for (i = 0; i < 144; i++)
        CTab[i] = table[CTab[i]];
    for (i = 0; i < 208; i++)
        HTab[i] = table[HTab[i]];
    for (i = 0; i < 32; i++)
        LTab[i] = table[LTab[i]];
    for (i = 0; i < 24; i++) {
        CTabB[i] = table[CTabB[i]];
        CTabR[i] = table[CTabR[i]];
    }
    for (i = 0; i < 16; i++)
        PherColorTab[i] = table[PherColorTab[i]];
}

int far pascal WINMAIN(int instance, int previousInstance,
                       char far *commandLine, int show)
{
    extern int far effectsOnFlag;
    extern int far songsOnFlag;
    int oldWindow;
    int dc;
    int caps;

    int messageStatus;
    int accelerators;
    struct WinBucket far *bucket;
    int i;
    struct WinRect client;
    struct WinMsg message;
    char buttonText[32];
    char titleText[32];

    messageStatus = 1;
    oldWindow = FindWindow("AntRoot", (char far *)0);
    if (oldWindow != 0) {
        BringWindowToTop(oldWindow);
        return 0;
    }

    SetDebugFlag(1);
    if (previousInstance == 0)
        if (!InitApplication(instance))
            return 0;
    if (!InitInstance(instance, show))
        return 0;
    if (memcmp(regName, "YYYYYYYYYY", 11) == 0) {
        PopMsg("Program not installed correctly.\nPlease re-install.");
        return 0;
    }

    caps = 4;
    dc = GetDC(0);
    if (Escape(dc, 8, 2, &caps, 0) != 0 ||
        (GetDeviceCaps(dc, 0x26) & 0x100) != 0) {
        paletteFlag = 1;
        SetUpPalette(paletteFlag);
    } else if (GetDeviceCaps(dc, 0x0c) < 8 &&
               GetDeviceCaps(dc, 0x0e) < 8) {
        if (GetDeviceCaps(dc, 0x0c) <= 1)
            GetDeviceCaps(dc, 0x0e);
    }
    ReleaseDC(0, dc);

    IBMInitStuff(commandLine);
    if (win_handles[0x22] != 0) {
        GetClientRect(mainRootWnd, &client);
        win_Recalc(0x2200);
        bucket = win_handles[0x22];
        win_hwnd[0x22] = ribbonBarWnd;

        SetProp(ribbonBarWnd, "INDEX", 0x2200);
        SetWindowPos(win_hwnd[0x22], 0, 0, 0, client.right,
                     *(int far *)&bucket->header[6] -
                     *(int far *)&bucket->header[2], 2);
        SetWindowPos(rootWnd, 0, 0,
                     *(int far *)&bucket->header[6] -
                     *(int far *)&bucket->header[2], 0, 0, 1);
        SetWindowPos(rootWnd, 0, 0, 0, client.right,
                     *(int far *)&bucket->header[2] -
                     *(int far *)&bucket->header[6] + client.bottom, 2);
        InvalidateRect(win_hwnd[0x22], (struct WinRect far *)0, 0);
        UpdateWindow(win_hwnd[0x22]);
    }

    db_SetDataBase("sound");
    snd_Install();
    OptionStates[0] = GetProfileInt("SimAnt", "autotrack",
                                    OptionStates[0]);
    OptionStates[1] = GetProfileInt("SimAnt", "music",
                                    OptionStates[1]);
    OptionStates[2] = GetProfileInt("SimAnt", "effects",
                                    OptionStates[2]);
    OptionStates[3] = GetProfileInt("SimAnt", "events",
                                    OptionStates[3]);
    OptionStates[4] = GetProfileInt("SimAnt", "messages",
                                    OptionStates[4]);
    OptionStates[5] = GetProfileInt("SimAnt", "silly",
                                    OptionStates[5]);
    songsOnFlag = OptionStates[1];
    effectsOnFlag = OptionStates[2];

    if (displayType & 1) LoadMonoPats();
    if (displayType == 10) PatchColorArrays();
    ShowIntro();
    CustomerIDDialog();
    if (NewGame(1) < 0) {

        Quit("SimAnt cancelled.", 0);
        CleanUp();
        message.wParam = 0;
    } else {
        lpTimerFunc = MakeProcInstance((WindowProc)MYTIMERFUNC, hInst);
        for (i = 0; i < 8; ++i) {
            sprintf(buttonText, "mapuserbutton%d", i);
            mapUserButton[i] = GetProfileInt("SimAnt", buttonText,
                                             mapUserButton[i]);
            SetUserButton(0x2210 + i, mapUserButton[i]);
            sprintf(buttonText, "yarduserbutton%d", i);
            yardUserButton[i] = GetProfileInt("SimAnt", buttonText,
                                              yardUserButton[i]);
            SetUserButton(0x230b + i, yardUserButton[i]);
        }
        SetMenuEntries();
        LoadFancyCursor();
        UDcntr = 0;
        UDMapFlip = 0;
        SetTimer(rootWnd, 0, 0x11, lpTimerFunc);
        accelerators = LoadAccelerators(hInst, "AcceleratorTable");

        if (mainRootWnd != 0) {
            do {
                messageStatus = GetMessage(&message, 0, 0, 0);
                if (messageStatus == 0)
                    break;
                if (!TranslateAccelerator(rootWnd, accelerators, &message)) {
                    TranslateMessage(&message);
                    DispatchMessage(&message);
                }
            } while (mainRootWnd != 0);
        }
        if (GetCapture() != 0) {
            WinPrintf("ReleasingCapture(quit)\n");
            ReleaseCapture();
        }
        WriteProfileString("SimAnt", "autotrack",
                           OptionStates[0] ? "1" : "0");
        WriteProfileString("SimAnt", "music",
                           OptionStates[1] ? "1" : "0");
        WriteProfileString("SimAnt", "effects",
                           OptionStates[2] ? "1" : "0");
        WriteProfileString("SimAnt", "events",
                           OptionStates[3] ? "1" : "0");
        WriteProfileString("SimAnt", "messages",
                           OptionStates[4] ? "1" : "0");
        WriteProfileString("SimAnt", "silly",
                           OptionStates[5] ? "1" : "0");
        for (i = 0; i < 8; ++i) {
            sprintf(buttonText, "mapuserbutton%d", i);
            sprintf(titleText, "%d", mapUserButton[i]);
            WriteProfileString("SimAnt", buttonText, titleText);
            sprintf(buttonText, "yarduserbutton%d", i);
            sprintf(titleText, "%d", yardUserButton[i]);
            WriteProfileString("SimAnt", buttonText, titleText);
        }
        FreeProcInstance((WindowProc)MYTIMERFUNC);
    }
    if (messageStatus != 0)
        return 0;
    return message.wParam;
}

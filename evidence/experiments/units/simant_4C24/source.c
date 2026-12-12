struct Event {
    int x, y, state, window;
    long when;
    unsigned int code;
};
extern int far GameSpeed;
extern int far GamePaused;
extern int far OptionStates[];
extern int far songsOnFlag;
extern int far effectsOnFlag;
extern void far SetMenuItemState(int item, int state);
extern void far SetMenuOptionText(int item, char far *text);
extern void far UpdateUserButtons(void);
extern int far CurGameTool;
extern char far * far * far WindPromptStrs;
extern void far EndLifeTransferMode(void);
extern void far EndTargetMode(void);
extern void far EditMessage(char far *text, long position, int mode);
extern void far clip_SetWin(int window);
extern void far clip_Off(void);
extern void far win_SetObjSelectedState(int objectNumber, int selected);
extern int near rootWnd;
extern char far helpFile[];
extern int far pascal WinHelp(int window, char far *file,
                              unsigned int command, unsigned long data);
extern int near YardMode;
extern int near MapPlane;
extern int near win_hwnd[];
extern int far fileWaitFlag;
extern void far WinPrintf(char far *format, ...);
extern void far myBeginSong(unsigned int song, unsigned int priority);
extern void far OpenEditWindow(void);
extern void far AboutDialog(void);
extern int far NewGame(int mode);
extern void far OpenMapYard(void);
extern void far OpenModeWindow(void);
extern void far OpenCasteWindow(void);
extern void far OpenHistoryWindow(void);
extern void far OpenInfoWindow(void);
extern void far ScoreDialog(void);
extern void far SetYardMode(int mode);
extern void far SetMapPlane(int plane);
extern int far win_IsWinOpen(int window);
extern void far MapToYard(void);
extern void far win_Swap(int first, int second);
extern void far pascal UpdateWindow(int window);
extern int far pascal BringWindowToTop(int window);
extern void MakeEditOpen(void);
extern void far StopSong(void);

void far SetPause(int value);

void far SetMenuEntries(void)
{
    int item;
    int i;

    for (item = 0x43; item <= 0x46; item++)
        SetMenuItemState(item, (item - GameSpeed == 0x43) ? 0x10 : 0x20);
    SetMenuOptionText(0x41, GamePaused ? "Un&pause\tShift+0" : "&Pause\tShift+0");
    for (i = 0, item = 0x31; item <= 0x36; i++, item++)
        SetMenuItemState(item, OptionStates[i] ? 0x10 : 0x20);
    UpdateUserButtons();
    songsOnFlag = OptionStates[1];
    effectsOnFlag = OptionStates[2];
}

void far PauseGame(int value)
{
    SetPause(value);
}

void far SetPause(int value)
{
    if (value == 0) {
        if (CurGameTool == 10)
            EndLifeTransferMode();
        else if (CurGameTool == 11)
            EndTargetMode();
    }
    GamePaused = value;
    if (value != 0) {
        if (CurGameTool == -1)
            EditMessage(WindPromptStrs[2], -2L, 1);
        else if (CurGameTool == 10)
            EditMessage(WindPromptStrs[3], -2L, 1);
        else if (CurGameTool == 11)
            EditMessage(WindPromptStrs[17], -2L, 1);
    } else
        EditMessage(0L, -2L, 1);
    clip_SetWin(0);
    win_SetObjSelectedState(0xf, value);
    clip_Off();
    SetMenuEntries();
}

void ProcMenuHelp(unsigned int context)
{
    WinHelp(rootWnd, helpFile, 1, (unsigned long)(unsigned int)context);
}

void far ProcMenu(struct Event far *ev)
{
    int item;
    int n;

    WinPrintf("ProcMenuIndex: %#x\n", ev->code);
    item = ev->code & 0xff;
    switch (item) {

    case 0x1:
        AboutDialog();
        break;
    case 0x3:
        myBeginSong(0x2711, 0x7e);
        NewGame(0);
        break;
    case 0x4:
    case 0x5:
    case 0x6:
    case 0x8:
        fileWaitFlag = item;
        break;
    case 0x11:
        OpenEditWindow();
        break;
    case 0x12:
        OpenMapYard();
        break;
    case 0x13:
        OpenModeWindow();
        break;
    case 0x14:
        OpenCasteWindow();
        break;
    case 0x15:
        OpenHistoryWindow();
        break;
    case 0x16:
        OpenInfoWindow();
        break;
    case 0x17:
        ScoreDialog();
        break;
    case 0x18:
        WinHelp(rootWnd, helpFile, 3, 0L);
        break;
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
        n = item - 0x21;
        if (n != YardMode)
            SetYardMode(n);
        if (MapPlane != 0)
            SetMapPlane(0);
        if (!win_IsWinOpen(0x1900))
            MapToYard();
        if (win_IsWinOpen(0x2200) && !win_IsWinOpen(0x2300)) {
            win_Swap(0x2200, 0x2300);
            UpdateWindow(win_hwnd[35]);
        }
        BringWindowToTop(win_hwnd[25]);
        break;
    case 0x26:
        SetMapPlane(1);
        MakeEditOpen();
        break;
    case 0x27:
        SetMapPlane(2);
        MakeEditOpen();
        break;
    case 0x28:
        SetMapPlane(3);
        MakeEditOpen();
        break;
    case 0x32:
        StopSong();
    toggle:
        OptionStates[item - 0x31] = !OptionStates[item - 0x31];
        SetMenuEntries();
        break;
    case 0x41:
        GamePaused ^= 1;
        SetPause(GamePaused);
        break;
    case 0x43:
        n = 0;
        goto speed;
    case 0x44:
        n = 1;
        goto speed;
    case 0x45:
        n = 2;
        goto speed;
    case 0x46:
        n = 3;
    speed:
        GameSpeed = n;
        SetMenuEntries();
        break;
    default:
        if (item >= 0x31 && item <= 0x36)
            goto toggle;
        break;
    }
    WinPrintf("ProcMenuEvent: %#x\n", item);
}

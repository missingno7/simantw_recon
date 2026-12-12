struct BitmapSize { int width, height; };
extern long far initialMemory;
extern int far isdigit();
extern int far stricmp(char far *, char far *);
extern void far WinPrintf(char far *, ...);
void far GBoxFill(int, int, int, int, int);
void far ReadConfig(void);
void far MSClipStart(int);
void far MSClipEnd(void);
long far TickCount(void);
void far RedrawScreen(void);
void far Punt(char far *, ...);

extern unsigned int near hInst;
extern int far hHelpCursor;
extern char far * far helpFileName;
extern unsigned int far pascal LoadCursor(unsigned int instance, char far *name);
extern char far *getcwd(char far *buffer, int maxlen);
extern unsigned int strlen(const char far *s);
extern char far *strcat(char far *dest, const char far *src);
extern char __based(__segname("PACK")) helpFile[256];

extern int far pascal GetDesktopWindow(void);
extern int far pascal GetDC(int window);
extern int far pascal GetDeviceCaps(int dc, int index);
extern int far pascal ReleaseDC(int window, int dc);

extern int far sprintf(char far *buffer, char far *format, ...);

extern void far db_SetDataBase(char far *text);
extern signed char near displayType;

extern int near musicDevice;
extern char near debugOn;
extern char near mouseBug;

extern int near rootWnd;

extern int near screenWidth;
extern int near screenHeight;

extern char far * far usageStr;
extern char far * far notEnoughMemoryStr;
extern char far * far graphicsName;
extern char far * far iniPath;
extern int far iniDrive;

extern void far mem_Debugging(int value);
extern unsigned long far RallocMemoryFree(void);
extern char far * far getenv(const char far *name);

extern int far pascal LSTRLEN(const char far *text);

extern int far pascal _lopen(char far *path, int mode);
extern int far pascal _lclose(int handle);

extern int far pascal MessageBox(int window, char far *text,
                                  char far *caption, unsigned style);

extern void far SetMenuEntries(void);
extern void far LoadTiles(void);
extern void far InitApplicationStuff(void);
extern void InitApplicationWindows(void);
extern int far InitMenu(int option);
extern void InitPalette(void);
extern void far win_SetPalette(int which);

extern int far ConvColor(int color);

extern void far gr_BitMapSize(struct BitmapSize far *size, int bitmap);
extern void far win_DrawBitMap(int x, int y, unsigned int bitmap);

extern int far WaitedEnough(long far *timer, int delay);

extern unsigned long far mem_Flush(void);
extern unsigned long far ralloc_CompressMemory(void);
extern void far exit(int status);

extern int far read(int fd, void far *buffer, unsigned int count);
extern int far isspace(int character);

extern char far * far configFileName;
extern char far * far configFileMissingStr;

extern int far pascal _lread(int fd, void far *buffer, int count);

void far SetHelpCursor(void)
{
    unsigned int length;
    hHelpCursor = LoadCursor(hInst, "HelpCursor");
    getcwd(helpFile, 0x100);
    length = strlen(helpFile);
    if (helpFile[length - 1] != 0x5c)
        strcat(helpFile, "\\");
    strcat(helpFile, helpFileName);
}

int DetectDisplay(void)
{
    int window;
    int dc;

    window = GetDesktopWindow();
    dc = GetDC(window);
    if (GetDeviceCaps(dc, 12) == 1 && GetDeviceCaps(dc, 14) == 1) {
        ReleaseDC(window, dc);
        return 9;
    }
    ReleaseDC(window, dc);
    return 10;
}

void far InitGraphics(char far *labels)
{
    char buffer[100];
    char far * displayNames[11] = {
        "hcega", "mono", "tdyga", "mono", "lcega", "mono",
        "l256", "mono", "hcega", "mwin", "winga"
    };

    if (displayType == -1)
        displayType = DetectDisplay();
    sprintf(buffer, "%s%s", displayNames[displayType], labels);
    WinPrintf("db_SetDataBase: %s\n", buffer);
    db_SetDataBase(buffer);
}

void far IBMInitStuff(char far *line)
{
    int i;
    long v;
    struct BitmapSize size;
    long t;
    int first;
    int bitmaps[11] = { 0x6d60, 0, 0x6d61, 0x6d62, 0x6d61, 0x6d62,
                        0, 0x6d62, 0x6d63, 0x6d62, 0x6d63 };

    musicDevice = -1;
    ReadConfig();
    if (line && LSTRLEN(line) > 0) {
        i = 0;
        while (line[i]) {
            first = i;
            if (line[i] != ' ')
                while (line[i] && line[++i] != ' ')
                    ;
            if (line[first] != '\\')
                continue;
            v = line[first+2];
            switch (line[first+1]) {
            case '!':
                debugOn = v != '-';
                mem_Debugging(debugOn);
                break;
            case 'b':
                mouseBug = 1;
                break;
            case 'd':
                switch (v) {
                case '2':
                    displayType = 6;
                    break;
                case '?':
                    displayType = -1;
                    break;
                case 'E':
                    displayType = 0;
                    break;
                case 'H':
                    displayType = 3;
                    break;
                case 'M':
                    displayType = 5;
                    break;
                case 'T':
                    displayType = 2;
                    break;
                case 'V':
                    displayType = 8;
                    break;
                case 'W':
                    displayType = 10;
                    break;
                case 'e':
                    displayType = 4;
                    break;
                case 'm':
                    displayType = 7;
                    break;
                case 'w':
                    displayType = 9;
                    break;
                default:
                    MessageBox(rootWnd, usageStr, "Message", 0x30);
                    exit(4);
                }
                break;
            case 's':
                if (isdigit(v))
                    musicDevice = v - '0';
                break;
            }
        }
    }
    if (getenv("BUG") && stricmp(getenv("BUG"), "MSMOUSE") == 0)
        mouseBug = 1;
    initialMemory = RallocMemoryFree();
    if (!debugOn && initialMemory < 1000000L) {
        MessageBox(rootWnd, notEnoughMemoryStr, "Message", 0x30);
        exit(1);
    }
    iniPath = getcwd(0, 0);
    iniDrive = *iniPath;
    v = strlen(iniPath) - 1;
    if (iniPath[v] == '\\')
        iniPath[v] = 0;
    if ((i = _lopen("language.dat", 0)) > 0) {
        _lclose(i);
        db_SetDataBase("language");
    }
    db_SetDataBase("shared");
    switch (displayType) {
    case 2:
    case 4:
        db_SetDataBase("lrshare");
    }
    InitGraphics(graphicsName);
    switch (displayType) {
    case 0: win_SetPalette(1); break;
    case 8: win_SetPalette(0); break;
    case 10: InitPalette(); break;
    }
    mem_Flush();
    ralloc_CompressMemory();
    t = TickCount();
    SetHelpCursor();
    if (!InitMenu(0))
        Punt("Cannot load menu");
    MSClipStart(rootWnd);
    GBoxFill(0, 0, screenWidth, screenHeight, ConvColor(15));
    i = bitmaps[displayType];
    gr_BitMapSize(&size, i);
    win_DrawBitMap((screenWidth - size.width) / 2, (screenHeight - size.height) / 2, i);
    MSClipEnd();
    SetMenuEntries();
    LoadTiles();
    InitApplicationStuff();
    InitApplicationWindows();
    SetMenuEntries();
    while (!WaitedEnough(&t, 0x48))
        ;
    RedrawScreen();
}

void far ReadWord(int fd, char far *buf)
{
    char c;

    while (read(fd, &c, 1) && isspace(c))
        ;
    do
        *buf++ = c;
    while (read(fd, &c, 1) && !isspace(c));
    *buf = 0;
}

void far SkipWords(int fd, int n)
{
    char buf[30];

    while (n--)
        ReadWord(fd, buf);
}

void far ReadConfig(void)
{
    char mode;
    char lang;
    int fd;
    char far *msg;

    if ((fd = _lopen(configFileName, 0)) <= 0) {
        msg = configFileMissingStr;
        goto fail;
    } else {
        SkipWords(fd, 2); _lread(fd, &mode, 1);
        SkipWords(fd, 2); _lread(fd, &lang, 1);
        _lclose(fd);
        switch (mode) {
        case '?':
            displayType = -1;
            break;
        case 'E':
            displayType = 0;
            break;
        case 'H':
            displayType = 3;
            break;
        case 'M':
            displayType = 5;
            break;
        case 'T':
            displayType = 2;
            break;
        case 'V':
            displayType = 8;
            break;
        case 'W':
            displayType = 10;
            break;
        case 'e':
            displayType = 4;
            break;
        case 'm':
            displayType = 7;
            break;
        case 'w':
            displayType = 9;
            break;
        default:
            msg = "Bad 'Display Mode' in configuration file";
fail:
            MessageBox(rootWnd, msg, "Message", 0x30);
            exit(1);
        }
    }
    if (isdigit(lang))
        musicDevice = lang - '0';
}

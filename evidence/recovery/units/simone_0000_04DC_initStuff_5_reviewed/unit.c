#define STR_WINDOW_TITLES 0x3e8
#define STR_SCENARIO_NAMES 0x3e9
#define STR_WINDOW_PROMPTS 0x3f2
#define STR_ADVICE 0x3fc
#define STR_HISTORY_GRAPH_LABELS 0x41a
#define STR_EGG_STAGES 0x44c
#define STR_CASTE_NAMES 0x44d
#define STR_ACTIVITY_NAMES 0x44e
#define STR_CARRIED_LOAD_NAMES 0x44f
#define STR_HUMAN_BALLOONS 0x4b0
#define STR_SPIDER_BALLOONS 0x4ba
#define STR_BLACK_FIGHT_BALLOONS 0x4c4
#define STR_RED_FIGHT_BALLOONS 0x4ce
#define STR_EGG_BALLOONS 0x4d8
#define STR_QUEEN_BALLOONS 0x4e2
#define STR_REST_BALLOONS 0x4ec
#define STR_MISCELLANEOUS 0x708
#define STR_END_GAME_RATINGS 0x76c

typedef unsigned Handle;
typedef char far * far *StrList;

void far PrepareStrings(void);
extern Handle far db_LoadObject(int object, int kind, int flags);
extern int far WinPrintf(char far * format, ...);
extern void far Quit(char far *message, int code);
extern void far FlipHandleWords(Handle h);
extern char far * far FracSineTab;
extern char far * far mem_Lock(Handle h);
extern int far mem_Unlock(Handle h);
void far SimAllocate(void);
extern void far initSimWindows(void);
extern void far OverlayOutsideTiles(void);
extern int far BootUpGame(void);
extern void far InitSimVars(void);
extern void far SeedSRand(void);
extern void far SeedRRand(void);
extern void far SetSimCursor(int cursor);

void far initStuff(void)
{
    Handle handle;
    int resourceError;

    PrepareStrings();
    handle = db_LoadObject(1000, 9, 0);
    if (handle == 0) {
        WinPrintf("Cannot GetResource (HEX, %d), ResErr %d\n", 1000, resourceError);
        Quit("MemDeath", handle);
    }
    FlipHandleWords(handle);
    FracSineTab = mem_Lock(handle);
    mem_Unlock(handle);
    SimAllocate();
    initSimWindows();
    OverlayOutsideTiles();

    if (BootUpGame() == 0) {
        InitSimVars();
        SeedSRand();
        SeedRRand();
    }
    SetSimCursor(0);
}

void far SimAllocate(void)
{
}

StrList far LoadStringAnt(int object);
extern StrList far MwinTitle;
extern StrList far ScenarioNameStrs;
extern StrList far WindPromptStrs;
extern StrList far AdviceStrs;
extern StrList far HistGraphStrs;
extern StrList far EggStr;
extern StrList far CasteStr;
extern StrList far ModeStr;
extern StrList far LoadStr;
extern StrList far BoyMsgs;
extern StrList far SpiderMsgs;
extern StrList far BFightMsgs;
extern StrList far RFightMsgs;
extern StrList far EggMsgs;
extern StrList far QueenMsgs;
extern StrList far RestMsgs;
extern StrList far EndGameRatingStrs;
extern StrList far MiscStrs;

void far PrepareStrings(void)
{
    MwinTitle = LoadStringAnt(STR_WINDOW_TITLES);
    ScenarioNameStrs = LoadStringAnt(STR_SCENARIO_NAMES);
    WindPromptStrs = LoadStringAnt(STR_WINDOW_PROMPTS);
    AdviceStrs = LoadStringAnt(STR_ADVICE);
    HistGraphStrs = LoadStringAnt(STR_HISTORY_GRAPH_LABELS);
    EggStr = LoadStringAnt(STR_EGG_STAGES);
    CasteStr = LoadStringAnt(STR_CASTE_NAMES);
    ModeStr = LoadStringAnt(STR_ACTIVITY_NAMES);
    LoadStr = LoadStringAnt(STR_CARRIED_LOAD_NAMES);
    BoyMsgs = LoadStringAnt(STR_HUMAN_BALLOONS);
    SpiderMsgs = LoadStringAnt(STR_SPIDER_BALLOONS);
    BFightMsgs = LoadStringAnt(STR_BLACK_FIGHT_BALLOONS);
    RFightMsgs = LoadStringAnt(STR_RED_FIGHT_BALLOONS);
    EggMsgs = LoadStringAnt(STR_EGG_BALLOONS);
    QueenMsgs = LoadStringAnt(STR_QUEEN_BALLOONS);
    RestMsgs = LoadStringAnt(STR_REST_BALLOONS);
    EndGameRatingStrs = LoadStringAnt(STR_END_GAME_RATINGS);
    MiscStrs = LoadStringAnt(STR_MISCELLANEOUS);
}

extern void far * far malloc(unsigned size);
extern void far * far memmove(void far *dst, void far *src, unsigned n);

StrList far LoadStringAnt(int object)
{
    Handle h;
    unsigned char far *p, *data;
    int count;
    StrList list;
    int i;
    int len;

    h = db_LoadObject(object, 4, 0);
    if (h == 0) {
        WinPrintf("\n\aWarning: Can't load strings: %d", object);
        return 0;
    }
    data = (unsigned char far *)mem_Lock(h);
    data++;
    count = *data++;
    p = data;
    list = (StrList)malloc((count + 1) * sizeof(char far *));
    for (i = 0; i < count; i++) {
        list[i] = p;
        len = *p;
        memmove(p, p + 1, len);
        p[len] = 0;
        p += len + 1;
    }
    list[i] = 0;
    mem_Unlock(h);
    return list;
}

void far CreateSimPats(void)
{
}

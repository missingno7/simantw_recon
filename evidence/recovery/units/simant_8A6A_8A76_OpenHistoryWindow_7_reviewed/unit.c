/* SIMANT_MODULE 8A6A. History window and graph drawing. */
#define WIN_HISTORY 0x1500
#define OBJ_HISTORY_FIRST_GRAPH_BUTTON (WIN_HISTORY | 0x3)
#define OBJ_HISTORY_LAST_GRAPH_BUTTON (WIN_HISTORY | 0xc)
#define OBJ_HISTORY_HELP (WIN_HISTORY | 0xd)
#define OBJ_HISTORY_GRAPH (WIN_HISTORY | 0xe)
#define OBJ_HISTORY_HELP_PICTURE (WIN_HISTORY | 0xf)

struct Rect { int left, top, right, bottom; };
struct Event { char reserved[12]; unsigned code; };
static int far histColor[20] = {0};
static char far histShown[20] = {0};
static int far graphColors[4] = { 0x43, 0x46, 0x49, 0x45 };
static int far shownGraphs[4] = { (int)0x8000, (int)0x8000, (int)0x8000, (int)0x8000 };
static int far freeColors = 0x0f;

extern int near win_hwnd[];
extern void far MSClipStart(int hwnd);
extern void far MSClipEnd(void);
extern void far win_Open();

/*
 * Open the history window using its retained graph-selection state.
 */
void far OpenHistoryWindow(void)
{
    win_Open(WIN_HISTORY);
}

extern void far DoWinHelp(int topic);
void far ToggleHistButton(int item);
extern void far clip_SetWin(int win);
extern int far ConvColor(int color);
extern void far win_FillObjRect(int obj, int color);
void far drawHistGraph(int graph, int hilite, int slot);
extern int far StillDown(void);
void far win_DrawHistoryWindow(int flags);
extern void far clip_Off(void);

/*
 * Handle history help, temporary numeric graph labels while held, and graph-selection
 * buttons.
 */
void far ProcHistoryEvent(struct Event far *ev)
{
    int i;

    switch (ev->code) {
    case OBJ_HISTORY_HELP:
        DoWinHelp(OBJ_HISTORY_HELP_PICTURE);
        break;
    case OBJ_HISTORY_GRAPH:
        clip_SetWin(WIN_HISTORY);
        MSClipStart(win_hwnd[21]);
        win_FillObjRect(OBJ_HISTORY_GRAPH, ConvColor(0));
        for (i = 0; i < 4; i++)
            if (shownGraphs[i] != (int)0x8000)
                drawHistGraph(shownGraphs[i], 1, i);
        while (StillDown())
            ;
        win_DrawHistoryWindow(3);
        clip_Off();
        MSClipEnd();
        break;
    default:
        if (ev->code >= OBJ_HISTORY_FIRST_GRAPH_BUTTON && ev->code <= OBJ_HISTORY_LAST_GRAPH_BUTTON)
            ToggleHistButton(ev->code);
        break;
    }
}

extern void far * far memmove(void far *dst, void far *src, unsigned n);
extern void far win_MakeObjUnselected(int obj);

/*
 * Toggle a retained history series, maintaining at most four displayed graphs and
 * allocating/releasing their four colors; redraw afterward.
 */
void far ToggleHistButton(int item)
{
    int i;
    int g;
    int c;
    int bit;

    clip_SetWin(WIN_HISTORY);
    g = item - OBJ_HISTORY_FIRST_GRAPH_BUTTON;
    if (histShown[g]) {
        for (i = 0; i < 4; i++)
            if (shownGraphs[i] == g) {
                memmove(&shownGraphs[i], &shownGraphs[i + 1], (4 - i) * 2);
                shownGraphs[3] = (int)0x8000;
                break;
            }
        histShown[g] = 0;
        freeColors |= 1 << histColor[g];
    } else {
        histShown[g] = 1;
        if ((i = shownGraphs[3]) != (int)0x8000) {
            histShown[i] = 0;
            win_MakeObjUnselected(i + OBJ_HISTORY_FIRST_GRAPH_BUTTON);
            freeColors |= 1 << histColor[i];
        }
        memmove(&shownGraphs[1], &shownGraphs[0], 6);
        shownGraphs[0] = g;
        c = 0;
        bit = 1;
        for (; c < 4; c++, bit <<= 1)
            if (freeColors & bit) {
                freeColors &= ~bit;
                histColor[g] = c;
                break;
            }
    }
    MSClipStart(win_hwnd[21]);
    win_DrawHistoryWindow(3);
    MSClipEnd();
    clip_Off();
}

extern int far H_BPop[64];
extern int far H_RPop[64];
extern int far H_BFood[64];
extern int far H_RFood[64];
extern int far H_BHeal[64];
extern int far H_RHeal[64];
extern int far H_FoodA[64];
extern int far H_ADead[64];
extern int far H_PDead[64];
extern int far H_FDead[64];
extern long far OverallScore;
extern int far BColoniesStarted;
extern int far RColoniesStarted;
extern int far BColoniesKilled;
extern int far RColoniesKilled;
extern int far HistStart;
extern int far HistCnt;
extern long far BAntsEaten;
extern long far BAntsExpired;
extern long far BAntsKilled;
extern long far RAntsEaten;
extern long far RAntsExpired;
extern long far RAntsKilled;
extern long far TotalEggsLaidB;
extern long far TotalEggsDiedB;

/*
 * Zero history samples and loss/egg counters; newGame==1 additionally resets OverallScore
 * and colony-start/kill statistics. Reset the ring to start=63 and count=0.
 */
void far ClearHistory(int newGame)
{
    int i;

    for (i = 0; i < 64; i++) {
        H_BPop[i] = 0;
        H_RPop[i] = 0;
        H_BFood[i] = 0;
        H_RFood[i] = 0;
        H_BHeal[i] = 0;
        H_RHeal[i] = 0;
        H_FoodA[i] = 0;
        H_ADead[i] = 0;
        H_PDead[i] = 0;
        H_FDead[i] = 0;
    }
    if (newGame == 1) {
        OverallScore = 0;
        BColoniesStarted = 1;
        RColoniesStarted = 1;
        BColoniesKilled = 0;
        RColoniesKilled = 0;
    }
    HistStart = 0x3f;
    HistCnt = 0;
    BAntsEaten = 0;
    BAntsExpired = 0;
    BAntsKilled = 0;
    RAntsEaten = 0;
    RAntsExpired = 0;
    RAntsKilled = 0;
    TotalEggsLaidB = 0;
    TotalEggsDiedB = 0;
}

/*
 * Clear and repaint up to four selected graph series when content flag 2 is set.
 */
void far win_DrawHistoryWindow(int flags)
{
    int i;

    if (flags & 2) {
        win_FillObjRect(OBJ_HISTORY_GRAPH, ConvColor(0));
        i = 0;
        while (i < 4) {
            if (shownGraphs[i] != (int)0x8000)
                drawHistGraph(shownGraphs[i], 0, i);
            i++;
        }
    }
}

extern void far win_GetObjRect(int obj, struct Rect far *rect);
extern int far * far HistGraphs[];
extern int far * far AltHistGraphs[];
extern void far GLine(int, int, int, int, int);
extern char far * far * far HistGraphStrs;
extern int far sprintf(char far *buf, char far *fmt, ...);
extern void far GSetAttrib(int, int, int);
extern void far font_SetFont(int font);
extern int far font_FontHeight(void);
extern void far font_PrintStr(int x, int y, char far *text);
extern int far font_StringWidth(char far *text);
extern void far GBoxOutline(int, int, int, int, int);


/*
 * Scale and draw a 64-slot history series, using its paired series for the common vertical
 * range; label with the series name or current value.
 */
void far drawHistGraph(int graph, int hilite, int slot)
{
    struct Rect r;
    int color;
    int width;
    int height;
    int far *data2;
    int n;
    char label[20];
    int far *data;
    int j;
    int max;
    int mul;
    int div;
    int x;
    int y;
    int px;
    int py;
    char far *s;
    int ty;
    int th;

    color = ConvColor(graphColors[histColor[graph]]);
    win_GetObjRect(OBJ_HISTORY_GRAPH, &r);
    width = r.right - r.left - 0x40;
    r.bottom -= 8;
    r.top += 8;
    height = r.bottom - r.top;
    graph = (graph & 1) * 5 + (graph >> 1);
    data = HistGraphs[graph];
    data2 = AltHistGraphs[graph];
    j = (HistStart - HistCnt) & 0x3f;
    max = 0;
    for (n = 0; HistCnt > n; n++) {
        if (data[j] > max)
            max = data[j];
        if (data2[j] > max)
            max = data2[j];
        j = (j + 1) & 0x3f;
    }
    div = 1;
    mul = 1;
    if (max > 0) {
        for (; max * mul < height; mul++)
            ;
        if (mul > 1)
            mul--;
        else
            while (max / div > height)
                div++;
    }
    j = HistStart & 0x3f;
    x = r.left;
    if (div == 1)
        y = r.bottom - data[HistStart] * mul;
    else
        y = r.bottom - data[HistStart] / div;
    px = x;
    py = y;
    for (n = 1; n < 64; n++) {
        j = (j + 1) & 0x3f;
        x = n * width / 64 + slot + r.left;
        if (div == 1)
            y = r.bottom - data[j] * mul;
        else
            y = r.bottom - data[j] / div;
        GLine(px, py, x, y, color);
        px = x;
        py = y;
    }
    if (hilite == 0)
        s = HistGraphStrs[graph];
    else {
        sprintf(label, "%d", data[j]);
        s = label;
    }
    GSetAttrib(color, ConvColor(0), color);
    font_SetFont(3);
    font_PrintStr(x, ty = y - (th = font_FontHeight()) / 2, s);
    width = font_StringWidth(s);
    GBoxOutline(x - 1, ty - 1, width + x + 1, ty + th + 1, 1);
    font_SetFont(0);
}


extern int near BpopT;
extern int near RpopT;
extern int far FoodB;
extern int far FoodR;
extern int near HealthB;
extern int near HealthR;
extern int far FoodA;
extern int far win_IsWinOpen(int win);

/*
 * Append current population, food, health and black loss totals to the saved 64-slot
 * history ring, cap count at 63, advance the write index and repaint an open history
 * window.
 */
void far HistUpdate(void)
{
    H_BPop[HistStart] = BpopT;
    H_RPop[HistStart] = RpopT;
    H_BFood[HistStart] = FoodB;
    H_RFood[HistStart] = FoodR;
    H_BHeal[HistStart] = HealthB;
    H_RHeal[HistStart] = HealthR;
    H_FoodA[HistStart] = FoodA;
    H_ADead[HistStart] = (int)BAntsExpired;
    H_PDead[HistStart] = (int)BAntsEaten;
    H_FDead[HistStart] = (int)BAntsKilled;
    if (HistCnt < 0x3f)
        HistCnt++;
    HistStart = (HistStart + 1) & 0x3f;
    if (win_IsWinOpen(WIN_HISTORY)) {
        clip_SetWin(WIN_HISTORY);
        MSClipStart(win_hwnd[21]);
        win_DrawHistoryWindow(3);
        MSClipEnd();
        clip_Off();
    }
}

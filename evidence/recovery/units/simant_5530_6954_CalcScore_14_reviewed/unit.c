/* SIMANT_MODULE - scenario_dialogs. Constants from DOS ID headers. */
#define GAME_TYPE_FULL 2
#define GAME_TYPE_EXPERIMENT 3
#define WIN_SCORE 0x1800
#define OBJ_SCORE_FIRST_PERCENT (WIN_SCORE | 0x2)
#define OBJ_SCORE_OVERALL_TITLE (WIN_SCORE | 0xa)
#define OBJ_SCORE_OVERALL_VALUE (WIN_SCORE | 0xb)
#define OBJ_SCORE_CONTINUE (WIN_SCORE | 0xc)
#define PROMPT_CONTINUE 14
#define WIN_CASTE_POPULATION 0x1700
#define OBJ_CASTE_POPULATION_CONTENT (WIN_CASTE_POPULATION | 0x2)
#define OBJ_CASTE_POPULATION_BLACK_COLOR (WIN_CASTE_POPULATION | 0x3)
#define OBJ_CASTE_POPULATION_RED_COLOR (WIN_CASTE_POPULATION | 0x4)
#define GAME_RUNNING 0
#define GAME_TOOL_NORMAL -1
#define PROMPT_PAUSED 2
#define GAME_TOOL_LIFE_TRANSFER 10
#define PROMPT_EXCHANGE_BODY 3
#define GAME_TOOL_SPIDER_TARGET 11
#define PROMPT_SELECT_SPIDER_PREY 17
#define OPTION_EVENTS 3
#define WIN_PICTURE_TEXT_DIALOG 0x1e00
#define OBJ_PICTURE_TEXT_DIALOG_TEXT_COLOR (WIN_PICTURE_TEXT_DIALOG | 0x1)
#define WIN_END_GAME 0x400
#define OBJ_END_GAME_GAME_TYPE (WIN_END_GAME | 0x2)
#define OBJ_END_GAME_SCORE (WIN_END_GAME | 0x3)
#define OBJ_END_GAME_RATING (WIN_END_GAME | 0x4)
#define OPTION_MUSIC 1
#define SONG_END_GAME_LOSS 0x271a
#define SONG_END_GAME_WIN 0x2718
#define SONG_ANT_THEME_BASE 0x2713
#define WIN_ANIMATION_DIALOG 0x1a00
#define PIC_SPIDER_DIALOG_BACKGROUND 0x2ee0
#define OBJ_ANIMATION_DIALOG_PICTURE (WIN_ANIMATION_DIALOG | 0x1)
#define SND_SPIDER_DIALOG_EFFECT 0x2d
#define PIC_SPIDER_DIALOG_FRAME_BASE 0x2ee1
#define STR_DEATH_SPIDER_VENOM 0x2740
#define STR_DEATH_SPIDER_DRAINED 0x273f
#define PIC_NONE 0x0

long far CalcScore(int far *scores);
int far DoScenario(void);
void far DoWinHelp(unsigned int context);
void far ScoreDialog(void);
void far DrawCastePopUp(void);
void far SetDefaultWindPrompt(int mode);
void far PictStrnDialog(int picture, int object, int force);
void far PictureDialog(char far * far *, int, int, int);
void far EndGameDialog(void);
void far SpiderDialog(void);
void far CustomerIDDialog(void);


extern int far HistStart;
extern int far HistCnt;
extern int far H_BHeal[64];
extern int far H_BFood[64];
extern int far H_RFood[64];
extern long far TotalEggsLaidB;
extern long far TotalEggsDiedB;
extern int far BlackLost;
extern int far RedLost;
extern int far CurGameType;
extern int far BColoniesStarted;
extern int far RColoniesStarted;
extern int far BColoniesKilled;
extern unsigned char far YMapPopB[12][16];
extern int near MeHealth;
extern long far GameTime;

static char weights[8] = { 13, 17, 19, 23, 29, 31, 37, 41 };

/*
 * Fill eight history/colony percentage components and return the time-weighted score plus
 * GameTime; compute without updating the saved OverallScore cache.
 */
long far CalcScore(int far *scores)
{
    int i, j, k, n, historyIndex;
    int sum, sum2;
    long score, q;

    for (i = 0; i < 8; i++)
        scores[i] = 0;

    historyIndex = (HistStart - HistCnt) & 0x3f;
    sum = 0;
    for (k = 0; k < HistCnt; k++) {
        sum += H_BHeal[historyIndex];
        historyIndex = (historyIndex + 1) & 0x3f;
    }
    if (k > 0)
        scores[0] = sum / k;
    else
        scores[0] = 0;

    {
        historyIndex = (HistStart - HistCnt) & 0x3f;
        sum = sum2 = 0;
        for (k = 0; k < HistCnt; k++) {
            sum += H_BFood[historyIndex];
            sum2 += H_RFood[historyIndex];
            historyIndex = (historyIndex + 1) & 0x3f;
        }
        historyIndex = sum2 + sum;
        if (historyIndex > 0)
            scores[1] = (long)sum * 100 / historyIndex;
        else
            scores[1] = 0;
    }

    if (TotalEggsLaidB > 0)
        scores[2] = (TotalEggsLaidB - TotalEggsDiedB) * 100 / TotalEggsLaidB;
    else
        scores[2] = 100;

    n = BlackLost + RedLost;
    if (n > 0)
        scores[3] = BlackLost * 100 / n;
    else
        scores[3] = 100;

    if (CurGameType == GAME_TYPE_FULL || CurGameType == GAME_TYPE_EXPERIMENT) {
        n = RColoniesStarted + BColoniesStarted;
        if (n > 0)
            scores[4] = (long)BColoniesStarted * 100 / n;
        else
            scores[4] = 100;
        n = BColoniesKilled + BColoniesStarted;
        if (n > 0)
            scores[5] = (long)BColoniesStarted * 100 / n;
        else
            scores[5] = 100;

        sum = 0;
        for (j = 0; j < 16; j++)
            for (k = j < 5 ? 3 : 2; k < 12; k++)
                if (YMapPopB[k][j])
                    sum++;
        if (sum > 0)
            scores[6] = (long)sum * 100 / 155;
        else
            scores[6] = 0;

        sum = 0;
        for (j = 0; j < 16; j++)
            for (k = 0; k < 2 || (j < 5 && k < 3); k++)
                if (YMapPopB[k][j])
                    sum++;
        if (sum > 0)
            scores[7] = (long)sum * 100 / 37;
        else
            scores[7] = 0;
    }

    score = MeHealth;
    for (k = 0; k < 8; k++)
        score += (long)scores[k] * weights[k] * 51;

    if (CurGameType != GAME_TYPE_FULL) {
        score = score * 29 / 10;
        if (GameTime < 4100) {
            q = GameTime / 100;
            if (q <= 0)
                q = 1;
            score = q * score / 41;
        }
    } else {
        if (GameTime < 8100) {
            q = GameTime / 100;
            if (q <= 0)
                q = 1;
            score = q * score / 81;
        }
        score *= 5;
    }
    return GameTime + score;
}


struct DialogEvent {
    unsigned char unused1[12];
    unsigned int object;      /* +0xc */
    unsigned char unused2[2];
};

static char near scenarioPropName[] = "INDEX";

extern int near win_hwnd[];

extern void far win_Open(int window, ...);
extern void far win_Close(int objectNumber);
extern void far win_FlushEvents(void);
extern int far win_GetEvent(struct DialogEvent far *event);
extern void far UpdateAllWindows(void);

extern int far MySetCapture(int window);
extern void far MyReleaseCapture(void);

extern void far DialogClearWaitInit(void);
extern void far DialogClearWait(void);
extern int far DialogAbort(void);
extern void far DialogDone(void);

extern int far pascal IsWindowVisible(unsigned int window);
extern int far pascal GetAsyncKeyState(unsigned int key);
extern unsigned int far pascal GetProp(unsigned int window, char far *string);

int far DoScenario(void)
{
    struct DialogEvent event;
    int captured;

    win_Open(0x200);
    captured = MySetCapture(win_hwnd[2]);
    win_FlushEvents();
    DialogClearWaitInit();

    for (;;) {
        if (!win_GetEvent(&event) || event.object == 0x200) {
            DialogClearWait();
            if (DialogAbort()) {
                if (captured && IsWindowVisible(captured))
                    MySetCapture(captured);
                else
                    MyReleaseCapture();
                win_Close(0x200);
                DialogDone();
                return 0x205;
            }
            if (GetAsyncKeyState(0xd) & 0x8000) {
                if (captured && IsWindowVisible(captured))
                    MySetCapture(captured);
                else
                    MyReleaseCapture();
                win_Close(0x200);
                DialogDone();
                return 0x203;
            }
        } else {
            DialogDone();
            if (captured && IsWindowVisible(captured)) {
                GetProp(captured, scenarioPropName);
                MySetCapture(captured);
            } else {
                MyReleaseCapture();
            }
            win_Close(0x200);
            UpdateAllWindows();
            return event.object;
        }
    }
}

extern char far helpFile[];
extern int far pascal WinHelp(int window, char far *file,
                              unsigned int command, unsigned long data);

void far DoWinHelp(unsigned int context)
{
    extern int near rootWnd;
    WinHelp(rootWnd, helpFile, 1, (unsigned long)(context & 0xff00));
}

extern long far OverallScore;
extern void far win_SetObjFormatStr(int obj, ...);
extern char far * far * far WindPromptStrs;
extern void far font_SetFont(int font);
extern void far win_PrintfAtObj(int obj, char far *format, ...);
extern char far * far * far MiscStrs;
extern char far * far * far ScenarioNameStrs;

extern char far * far strcat(char far *dst, const char far *src);
extern void far win_LockWin(int win);
extern void far win_UnlockWin(int win);
extern int far win_Events(void);
extern int far win_IsWinOpen(int win);

void far win_DrawScoreWindow(int flags)
{
    int scores[8];
    char title[80];
    int i;

    if (!(flags & 2))
        return;
    OverallScore = CalcScore(scores);
    font_SetFont(4);
    if (CurGameType == GAME_TYPE_FULL) {
        for (i = 4; i < 8; i++)
            win_PrintfAtObj(OBJ_SCORE_FIRST_PERCENT + i, "%d%%", scores[i]);
    } else {
        for (i = 4; i < 8; i++)
            win_PrintfAtObj(OBJ_SCORE_FIRST_PERCENT + i, MiscStrs[16]);
    }
    font_SetFont(4);
    if (CurGameType == GAME_TYPE_EXPERIMENT) {
        win_PrintfAtObj(OBJ_SCORE_OVERALL_TITLE, MiscStrs[17]);
        win_PrintfAtObj(OBJ_SCORE_OVERALL_VALUE, MiscStrs[18]);
    } else {
        title[0] = 0;
        strcat(title, MiscStrs[13]);
        strcat(title, ScenarioNameStrs[CurGameType]);
        strcat(title, MiscStrs[14]);
        win_PrintfAtObj(OBJ_SCORE_OVERALL_TITLE, title);
        win_PrintfAtObj(OBJ_SCORE_OVERALL_VALUE, "%ld", OverallScore);
    }
}

void far ScoreDialog(void)
{
    int scores[8];
    struct DialogEvent ev;
    int i;

    OverallScore = CalcScore(scores);
    win_LockWin(WIN_SCORE);
    for (i = 0; i < 4; i++)
        win_SetObjFormatStr(OBJ_SCORE_FIRST_PERCENT + i, scores[i]);
    win_SetObjFormatStr(OBJ_SCORE_CONTINUE, WindPromptStrs[PROMPT_CONTINUE]);
    win_FlushEvents();
    win_Open(WIN_SCORE);
    MySetCapture(win_hwnd[24]);
    ev.object = 0;
    font_SetFont(0);
    DialogClearWaitInit();
    while (win_IsWinOpen(WIN_SCORE)) {
        DialogClearWait();
        if (win_Events() || DialogAbort()) {
            MyReleaseCapture();
            win_Close(WIN_SCORE);
        }
    }
    DialogDone();
    win_FlushEvents();
    win_UnlockWin(WIN_SCORE);
}

struct Rect { int left, top, right, bottom; };
struct Pt { int x, y; };
extern struct Rect far *near win_handles[];
extern int far GamePaused;
extern void far SetPause(int pause);
extern void far pascal GetClientRect(int window, struct Rect far *r);
extern int far pascal GetSystemMetrics(int index);
extern void far win_GetObjRect(int obj, struct Rect far *r);
extern void far ButtonHeldInit(void);
extern int far ButtonHeld(void);
extern void far MSClipStart(int window);
extern void far MSClipEnd(void);
extern int far sprintf(char far *buffer, char far *format, ...);
extern void far GBoxFill(int left, int top, int right, int bottom, int color);
extern int far LessonTemp;
extern int far font_CharWidth(int c);
extern int far font_FontHeight(void);
extern int near CastePopB[];
extern int near CastePopR[];
extern void far win_SetColorFromObjNum(int obj);
extern void far font_PrintStr(int x, int y, char far *text);
extern int near _foreColor;

void far DrawCastePopUp(void)
{
    struct Rect r;
    char buf[30];
    int a, b, y;  /* y holds digit width before row layout. */
    int half, rem, acc, gap, lineh, width, left, maxw, h;
    int i, max;

    struct Rect client, button;
    struct Rect far *window;
    int paused;
    extern int near rootWnd;

    paused = GamePaused;
    SetPause(1);
    LessonTemp = 1;
    half = 2;
    if (win_handles[34]) {
        GetClientRect(rootWnd, &client);
        win_GetObjRect(0x2201, &button);
        win_LockWin(WIN_CASTE_POPULATION);
        window = win_handles[23];
        win_Open(WIN_CASTE_POPULATION,
                 (button.right < client.right ? button.right : client.right)
                 + window->left - window->right - 2 * GetSystemMetrics(7), 0);
        win_UnlockWin(WIN_CASTE_POPULATION);
    } else
        win_Open(WIN_CASTE_POPULATION);
    MySetCapture(win_hwnd[23]);
    ButtonHeldInit();
    win_GetObjRect(OBJ_CASTE_POPULATION_CONTENT, &r);
    font_SetFont(2);
    maxw = 0;
    for (i = '0'; i <= '9'; i++) {
        y = font_CharWidth(i);
        if (y > maxw)
            maxw = y;
    }
    left = maxw * 4 + r.left + 2;
    width = r.right - left;
    lineh = font_FontHeight();
    gap = r.bottom - lineh * 12 - r.top;
    gap += 3;
    rem = gap % 5;
    acc = 0;
    gap /= 5;
    h = lineh;
    y = r.top;
    max = 1;
    for (i = 1; i < 6; i++) {
        if (CastePopB[i] > max)
            max = CastePopB[i];
        if (CastePopR[i] > max)
            max = CastePopR[i];
    }
    MSClipStart(win_hwnd[23]);
    for (i = 0; i < 6; i++, y += lineh * 2 + gap) {
        acc += rem;
        if (acc > 5) {
            y++;
            acc -= 5;
        }
        if (i == 5)
            y--;
        a = CastePopB[i] * (long)width / max;
        b = CastePopR[i] * (long)width / max;
        win_SetColorFromObjNum(OBJ_CASTE_POPULATION_BLACK_COLOR);
        sprintf(buf, "%d", CastePopB[i]);
        font_PrintStr(r.left, y, buf);
        if (i && a)
            GBoxFill(left, half / 2 + y, left + a, h - half + y - 1, _foreColor);
        win_SetColorFromObjNum(OBJ_CASTE_POPULATION_RED_COLOR);
        sprintf(buf, "%d", CastePopR[i]);
        font_PrintStr(r.left, h + y, buf);
        if (i && b)
            GBoxFill(left, half / 2 + h + y, left + b, h * 2 - half + y - 1, _foreColor);
    }
    MSClipEnd();
    font_SetFont(0);
    ButtonHeldInit();
    do
        win_Events();
    while (win_IsWinOpen(WIN_CASTE_POPULATION) && ButtonHeld());
    MyReleaseCapture();
    win_Close(WIN_CASTE_POPULATION);
    SetPause(paused);
}

extern int far CurGameTool;
extern void far EditMessage(char far * text, long pos, int mode);

/*
 * Restore the ribbon text for running, paused, body-exchange or spider-target mode,
 * passing the caller's redraw flag to EditMessage.
 */
void far SetDefaultWindPrompt(int mode)
{
    if (GamePaused == GAME_RUNNING)
        EditMessage(0L, -2L, mode);
    else if (CurGameTool == GAME_TOOL_NORMAL)
        EditMessage(WindPromptStrs[PROMPT_PAUSED], -2L, mode);
    else if (CurGameTool == GAME_TOOL_LIFE_TRANSFER)
        EditMessage(WindPromptStrs[PROMPT_EXCHANGE_BODY], -2L, mode);
    else if (CurGameTool == GAME_TOOL_SPIDER_TARGET)
        EditMessage(WindPromptStrs[PROMPT_SELECT_SPIDER_PREY], -2L, mode);
}

extern void far StopSimulation(void);
extern void far RestartSimulation(void);
extern int far OptionStates[];
extern char far * far * far LoadStringAnt(int object);
extern void far free(void far * block);
extern void far db_PurgeObject(int object, int kind);

/*
 * Load a string list and show its picture/text dialog when forced or Events is enabled,
 * then release the strings and resource.
 */
void far PictStrnDialog(int picture, int object, int force)
{
    int count;
    char far * far *strings;

    if (force || OptionStates[OPTION_EVENTS]) {
        StopSimulation();
        count = 0;
        strings = LoadStringAnt(object);
        if (strings)
            while (strings[count])
                count++;
        PictureDialog(strings, count, picture, force);
        if (strings) {
            free(strings);
            db_PurgeObject(object, 4);
        }
        RestartSimulation();
    }
}

extern void far gr_BitMapSize(struct Pt far *size, int id);
extern int far font_StringWidth(char far *text);
extern int far win_DrawBitMap(int x, int y, int id);
extern void far gr_CenterStrInRect(struct Rect far *rect, char far *text);
extern void far DialogWaitInit(int);
extern int far DialogAbortOrCont(void);

extern void far win_MakeObjSelectable(int obj);
extern int far win_IsWinInFront(int win);
extern void far win_DrawWindow(int win);
extern int far pascal BringWindowToTop(int window);
extern int far pascal MessageBeep(unsigned int kind);

static char far * far *pictureLines;
static int near pictureLineCount;
static unsigned int near pictureBitmap;
void far win_DrawPictureWindow(int flags)
{
    struct Rect rect;
    struct Pt size;
    int fontHeight;
    int x;
    int i;

    if (!(flags & 2))
        return;

    win_GetObjRect(0x1e00, &rect);

    if (pictureBitmap == 0) {
        rect.top += 2;
    } else {
        gr_BitMapSize(&size, pictureBitmap);
        x = (rect.left + rect.right - size.x) / 2;
        win_DrawBitMap(x, rect.top, pictureBitmap);
        rect.top += size.y + 2;
    }

    font_SetFont(4);
    fontHeight = font_FontHeight();
    win_SetColorFromObjNum(0x1e01);

    for (i = 0; i < pictureLineCount; i++) {
        rect.bottom = rect.top + fontHeight;
        gr_CenterStrInRect(&rect, pictureLines[i]);
        rect.top += fontHeight;
    }
}


void far PictureDialog(char far * far *strings, int count, int picture, int force)
{
    struct Pt size;
    int lineh, h, maxw, i, w;
    struct Rect r, client;
    extern int far rootWnd;
    int captured;
    struct DialogEvent ev;

    font_SetFont(4);
    lineh = font_FontHeight();
    if (picture)
        gr_BitMapSize(&size, picture);
    h = (picture ? size.y + 2 : 0) + count * lineh + 8;
    maxw = 50;
    for (i = 0; i < count; i++) {
        w = font_StringWidth(strings[i]);
        if (w > maxw)
            maxw = w;
    }
    pictureBitmap = picture;
    pictureLineCount = count;
    pictureLines = strings;
    GetClientRect(rootWnd, &client);
    maxw += 8;
    r.left = (client.right - maxw) >> 1;
    r.right = r.left + maxw;
    r.top = (client.bottom - h) >> 1;
    r.bottom = r.top + h;
    win_LockWin(WIN_PICTURE_TEXT_DIALOG);
    win_Open(WIN_PICTURE_TEXT_DIALOG, r.left, r.top, r.right, r.bottom);
    captured = MySetCapture(win_hwnd[30]);
    win_UnlockWin(WIN_PICTURE_TEXT_DIALOG);
    win_GetObjRect(WIN_PICTURE_TEXT_DIALOG, &r);
    DialogWaitInit(15);
    win_MakeObjSelectable(OBJ_PICTURE_TEXT_DIALOG_TEXT_COLOR);
    win_FlushEvents();
    while (!DialogAbortOrCont()) {
        if (win_GetEvent(&ev) && ev.object != WIN_PICTURE_TEXT_DIALOG)
            break;
        if (ev.object == WIN_PICTURE_TEXT_DIALOG) {
            ev.object = 0;
            MessageBeep(0);
        }
        if (!win_IsWinInFront(WIN_PICTURE_TEXT_DIALOG)) {
            BringWindowToTop(win_hwnd[30]);
            MSClipStart(win_hwnd[30]);
            win_DrawWindow(WIN_PICTURE_TEXT_DIALOG);
            MSClipEnd();
            MySetCapture(win_hwnd[30]);
        }
    }
    DialogDone();
    if (captured && IsWindowVisible(captured))
        MySetCapture(captured);
    else
        MyReleaseCapture();
    win_Close(WIN_PICTURE_TEXT_DIALOG);
    UpdateAllWindows();
    font_SetFont(0);
}

extern int far BlackWon;
extern void far myBeginSong(int id, int arg);
extern char far * far * far EndGameRatingStrs;
extern int far mySongIsDone(void);
extern int far SRand2(void);
extern int far NewGame(int a);
extern void far DialogAbortAll(void);
extern void far CleanUp(void);
extern void far pascal PostQuitMessage(int exitCode);

void far win_DrawEndGameWindow(int flags)
{
    int scores[8];
    long score, s;
    int level;

    if (!(flags & 2))
        return;
    score = CalcScore(scores);
    s = CurGameType == GAME_TYPE_FULL ? score / 5 : score;
    if (s < 214220L)
        level = 0;
    else if (s < 428440L)
        level = 1;
    else if (s < 642660L)
        level = 2;
    else if (s < 856880L)
        level = 3;
    else
        level = 4;
    if (BlackWon == 0)
        level += 5;
    font_SetFont(4);
    if (CurGameType >= 0 && CurGameType <= 3)
        win_PrintfAtObj(OBJ_END_GAME_GAME_TYPE, ScenarioNameStrs[CurGameType]);
    else
        win_PrintfAtObj(OBJ_END_GAME_GAME_TYPE, ScenarioNameStrs[GAME_TYPE_FULL]);
    win_PrintfAtObj(OBJ_END_GAME_SCORE, "%ld", score);
    win_PrintfAtObj(OBJ_END_GAME_RATING, EndGameRatingStrs[level]);
    font_SetFont(0);
}

void far EndGameDialog(void)
{
    int played, captured, done;
    struct DialogEvent ev;

    done = 0;
    if (OptionStates[OPTION_MUSIC]) {
        if (BlackWon == 0)
            myBeginSong(SONG_END_GAME_LOSS, 0x7e);
        else if (CurGameType == GAME_TYPE_FULL)
            myBeginSong(SONG_END_GAME_WIN, 0x7e);
        else
            myBeginSong(SONG_END_GAME_WIN, 0x7e);
    }
    EditMessage(0L, -2L, 1);
    win_Open(WIN_END_GAME);
    captured = MySetCapture(win_hwnd[4]);
    played = 0;
    UpdateAllWindows();
    win_MakeObjSelectable(0x401);
    while (win_IsWinOpen(WIN_END_GAME) && !done) {
        if (win_GetEvent(&ev) && ev.object == 0x401)
            done = 1;
        if (mySongIsDone() && !played) {
            played++;
            myBeginSong(SRand2() + SONG_ANT_THEME_BASE, 0x7e);
        }
    }
    if (captured && IsWindowVisible(captured)) {
        GetProp(captured, "INDEX");
        MySetCapture(captured);
    } else
        MyReleaseCapture();
    win_Close(WIN_END_GAME);
    UpdateAllWindows();
    DialogAbortAll();
    if (NewGame(0) < 0) {
        CleanUp();
        PostQuitMessage(0);
    }
}

extern void far win_SetObjBitmap(int obj, int bitmap);
extern void far myBeginSound(int sound, int a, int b);
extern long far MacTickCount(void);
extern int far AnTab[];
extern unsigned char near monoPat;
extern int far SRand1(unsigned range);

void far SpiderDialog(void)
{
    struct Rect r;
    long t;
    int bmp, frame, captured, message;

    win_LockWin(WIN_ANIMATION_DIALOG);
    bmp = PIC_SPIDER_DIALOG_BACKGROUND;
    win_SetObjBitmap(OBJ_ANIMATION_DIALOG_PICTURE, bmp);
    win_Open(WIN_ANIMATION_DIALOG);
    captured = MySetCapture(win_hwnd[26]);
    win_GetObjRect(OBJ_ANIMATION_DIALOG_PICTURE, &r);
    frame = 0;
    myBeginSound(SND_SPIDER_DIALOG_EFFECT, frame, 0x7e);
    MacTickCount();
    t = MacTickCount() + 8;
    DialogWaitInit(8);
    bmp = AnTab[frame] + PIC_SPIDER_DIALOG_FRAME_BASE;
    r.left += 0x2e;
    r.top += 0x4d;
    monoPat &= 0x7f;
    while (!DialogAbortOrCont()) {
        if (win_Events())
            break;
        if (MacTickCount() >= t) {
            t = MacTickCount() + 8;
            frame++;
            if (frame > 3) {
                frame = 0;
                myBeginSound(SND_SPIDER_DIALOG_EFFECT, frame, 0x7e);
            }
            bmp = AnTab[frame] + PIC_SPIDER_DIALOG_FRAME_BASE;
            MSClipStart(win_hwnd[26]);
            win_DrawBitMap(r.left, r.top, bmp);
            MSClipEnd();
        }
    }
    DialogDone();
    message = SRand1(2) ? STR_DEATH_SPIDER_VENOM : STR_DEATH_SPIDER_DRAINED;
    if (bmp) {
        MSClipStart(win_hwnd[26]);
        win_DrawBitMap(r.left, r.top, bmp);
        MSClipEnd();
    }
    PictStrnDialog(PIC_NONE, message, 1);
    win_FlushEvents();
    win_UnlockWin(WIN_ANIMATION_DIALOG);
    if (captured && IsWindowVisible(captured))
        MySetCapture(captured);
    else
        MyReleaseCapture();
    win_Close(WIN_ANIMATION_DIALOG);
    UpdateAllWindows();
}

extern char __based(__segname("SIMANT_DATA_GROUP")) regName[46];
extern unsigned int far custIDStrHandle;

extern unsigned int far db_LoadObject(int object, int kind, int lock);
extern void far *mem_Lock(unsigned int handle);
extern int far mem_Unlock(unsigned int handle);
extern char far * far DecodeString(char far *source);

void far CustomerIDDialog(void)
{
    unsigned int object83;
    unsigned int object84;
    char far *strings[6];

    object83 = db_LoadObject(0x83, 0x0a, 0);
    object84 = db_LoadObject(0x84, 0x0a, 0);

    strings[0] = (char far *)mem_Lock(object83);
    strings[1] = DecodeString(regName);
    strings[2] = " ";
    strings[3] = (char far *)mem_Lock(object84);
    strings[4] = (char far *)mem_Lock(custIDStrHandle);
    strings[5] = " ";

    win_FlushEvents();
    PictureDialog(strings, 6, 0, 1);

    mem_Unlock(object83);
    mem_Unlock(object84);
    mem_Unlock(custIDStrHandle);
    db_PurgeObject(0x83, 0x0a);
    db_PurgeObject(0x84, 0x0a);
}

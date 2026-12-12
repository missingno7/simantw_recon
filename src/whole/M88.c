/* ANTEDIT_MODULE A4BC..C19A. Yard window. */
#define MAP_MODE_YARD 0
#define GAME_RUNNING 0
#define PROMPT_NEED_REPRODUCTIVES 5
#define PROMPT_MATING_STARTED 6
#define PROMPT_FERTILIZE_FULL_ONLY 15
#define GAME_TYPE_FULL 2
#define YARD_VIEW_YARD 0
#define YARD_VIEW_STRATEGIC 2
#define YARD_VIEW_GRAPHIC 3
#define SND_REJECT 0x1
#define SND_MOWER 0x24
#define PIC_YARD_BIRD_FRAME_BASE 0x4e2
#define PIC_YARD_FOR_SALE 0x4ec
#define PIC_YARD_CAT_FRAME_BASE 0x514
#define PIC_YARD_MODE_BACKGROUND_BASE 0x1b58
#define PIC_YARD_DRAW_BACKGROUND 0x1b5a
#define PIC_YARD_RAIN 0x1b5d
#define PIC_YARD_BLACK_SWARM 0x1b5e
#define PIC_YARD_RED_SWARM 0x1b5f
#define PIC_YARD_HUMAN_FRAME_BASE 0x1f40
#define PIC_YARD_DOG_FRAME_BASE 0x2134
#define PIC_YARD_MOWER_FRAME_BASE 0x2260
#define PIC_HUMAN_BALLOON_BUFFER 0x7530
#define WIN_YARD 0x1900
#define OBJ_YARD_VIEWPORT (WIN_YARD | 0x2)
#define OBJ_YARD_BACKGROUND (WIN_YARD | 0x3)
#define OBJ_YARD_HELP_PICTURE (WIN_YARD | 0x6)
#define OBJ_YARD_PATCH (WIN_YARD | 0x7)
#define OBJ_YARD_YARD_HOUSE (WIN_YARD | 0x8)
#define OBJ_YARD_STRATEGIC (WIN_YARD | 0x9)
#define OBJ_YARD_GRAPHIC (WIN_YARD | 0xa)
#define OBJ_YARD_MATING (WIN_YARD | 0xb)
#define OBJ_YARD_DROP_QUEEN_MODE (WIN_YARD | 0xd)
#define OBJ_YARD_PLACE_QUEEN_MODE (WIN_YARD | 0xe)
#define OBJ_YARD_PLACE_QUEEN (WIN_YARD | 0x10)
#define OBJ_YARD_HELP (WIN_YARD | 0x11)
#define OBJ_YARD_MESSAGE (WIN_YARD | 0x14)

struct Pt { int x, y; };
struct Rect { int left, top, right, bottom; };
struct Event {
    unsigned char reserved[7], modifiers;
    struct Pt where;
    int code;
};
typedef unsigned int Handle;
#define YARD_HWND win_hwnd[25]

extern int near win_hwnd[];
extern int far win_IsWinOpen(int window);
extern void far win_Open(int window);
extern void far MSClipStart(int hwnd);
extern void far MSClipEnd(void);
extern void far pascal UpdateWindow(int hwnd);
extern void far pascal InvalidateRect(int hwnd, struct Rect far *rect, int erase);
extern void far WinPrintf(char far *format, ...);
extern void far UpdateLayQueenModeDisplay(void);
extern void far DoUserButton(int message, int index);
extern void far DoBookMark(int index);
extern int far win_IsPointInObj(struct Pt far *point, int object);
extern void far DoHealthSetY(struct Event far *event, int mode);
extern void far DoWarnSetB(struct Event far *event, int mode);
extern void far DrawCastePopUp(void);
extern void far Draw_SimYard(int mode, int force);
extern void far DrawAnimYardMessage(void);
extern void far DrawYardData(void);
extern void far DrawSimColonies(int mode);
extern void far DrawColonyBars(int mode);
extern void far myServiceSong(void);
extern void far win_GetObjRect(int obj, struct Rect far *rect);
extern void far gr_BitMapSize(struct Pt far *size, int id);
extern int far newMapForce, mapForce;
extern int far mapXsize, mapYsize;
extern struct Rect far mapTileRect;
extern int far ColonyUpdateFlag;
extern unsigned char near displayType;
extern void far AllocateMapBuffer(void);
extern void far * far mem_Lock(Handle h);
extern void far mem_Unlock(Handle h);
extern void far DoFastBitmap(int x, int y, int w, int h, void far *buf, int mask);
extern void far DoFastMonoBitmap(int x, int y, int w, int h, void far *buf);
extern long far TickCount(void);
extern char far * far mapMessage, * far editMessage;
extern long far mapMessageRemoveTime;
extern int far ConvColor(int color);
extern void far win_FillObjRect(int obj, int color);
extern int near BpopT, near RpopT, near MeHealth, near HealthR, near HealthB;
extern int near QueenStorageB, near ColonyTotalBlack, near ColonyTotalRed;
extern int far BlkWarnHealth, MeWarnHealth;
extern void far font_SetFont(int font);
extern void far win_PrintfAtObj(int object, char far *format, ...);
extern void far GInvBox(int x1, int y1, int x2, int y2);
extern void far win_DrawHBar(int objectNumber, long fraction);
extern void far * far memset(void far *dst, int value, unsigned count);

Handle near yardAnimHandle = 0;
static int near boyObject = -1;
static int near catObject = -1;
static int near birdObject = -1;
static int near dogObject = -1;
static int near mowerObject = -1;
static int near forSaleObject = -1;
Handle __based(__segname("YARD_DATA")) yardBalloon = 0;
Handle __based(__segname("YARD_DATA")) yardMsgBuf = 0;
int __based(__segname("YARD_DATA")) yardBalloonHandle = -1;
int __based(__segname("YARD_DATA")) yardMsgHandle = -1;
struct Balloon { int header[5], height; };
extern struct Balloon far * far yardBalloonPtr;
static int near rainObjects[15];
static int near blackObjects[17];
static int near redObjects[17];
int near patchRgn[8] = { 0xa9, 0x43, 0xc0, 0x43, 0xb9, 0x4a, 0xa2, 0x4a };
int near patchRgn2[8] = { 0xa9, 0x43, 0xc1, 0x43, 0xba, 0x4a, 0xa2, 0x4a };
static int near yardDrawFlag = 1;
static int near cursorShown = 0;

int far CheckRainArray(char far *label)
{
    int count;
    int near *cursor;

    count = 0;
    cursor = rainObjects;
    while (*cursor == -1) {
        ++count;
        ++cursor;
        if (cursor > &rainObjects[14])
            break;
    }
    if (count <= 14) {
        WinPrintf("%s", label);
        cursor = rainObjects;
        do {
            WinPrintf("(%d)", *cursor);
            ++cursor;
        } while (cursor <= &rainObjects[14]);
        WinPrintf("\n");
        return 1;
    }
    return 0;
}

void far YardArea(struct Event far *ev);
extern void far YardToMap(void);
extern int near YardMode;
extern void far SetYardMode(int mode);
extern int far CurGameType;
extern void far myBeginSound(int sound, int a, int b);
extern char far * far * far WindPromptStrs;
extern void far EditMessage(void far *text, long pos, int mode);
extern int near CastePopB[];
extern int near MeType;
extern int far FlyAwayB;
extern int far LayDownQueenMode;
extern void far win_MakeObjSelected(int obj);
extern void far PlaceQueenInYard(void);
void far UpdateYard(void);
extern void far win_MakeObjUnselected(int obj);
extern void far DoWinHelp(int win);

/*
 * Dispatch Yard view/patch/queen controls; a valid Full Game mating request sets
 * FlyAwayB=200, while placement spends queen stock through PlaceQueenInYard.
 */
void far ProcYardEvent(struct Event far *ev)
{
    int n;

    switch (ev->code) {
    case OBJ_YARD_VIEWPORT:
        YardArea(ev);
        break;
    case OBJ_YARD_PATCH:
        YardToMap();
        break;
    case OBJ_YARD_YARD_HOUSE:
        if (YardMode < YARD_VIEW_STRATEGIC)
            SetYardMode(YardMode ^ 1);
        else
            SetYardMode(YARD_VIEW_YARD);
        break;
    case OBJ_YARD_STRATEGIC:
        SetYardMode(YARD_VIEW_STRATEGIC);
        break;
    case OBJ_YARD_GRAPHIC:
        SetYardMode(YARD_VIEW_GRAPHIC);
        break;
    case OBJ_YARD_MATING:
        if (CurGameType != GAME_TYPE_FULL) {
            myBeginSound(SND_REJECT, 0, 0x7e);
            EditMessage(WindPromptStrs[PROMPT_FERTILIZE_FULL_ONLY], 180L, 1);
        } else {
            n = CastePopB[3] + CastePopB[4];
            if (MeType == 0x40 || MeType == 0x20)
                n--;
            if (n <= 0) {
                myBeginSound(SND_REJECT, 0, 0x7e);
                EditMessage(WindPromptStrs[PROMPT_NEED_REPRODUCTIVES], 180L, 1);
            } else {
                FlyAwayB = 200;
                EditMessage(WindPromptStrs[PROMPT_MATING_STARTED], 180L, 1);
            }
        }
        break;
    case OBJ_YARD_DROP_QUEEN_MODE:
        LayDownQueenMode = 1;
        UpdateLayQueenModeDisplay();
        break;
    case OBJ_YARD_PLACE_QUEEN_MODE:
        LayDownQueenMode = 0;
        UpdateLayQueenModeDisplay();
        break;
    case OBJ_YARD_PLACE_QUEEN:
        win_MakeObjSelected(OBJ_YARD_PLACE_QUEEN_MODE);
        win_MakeObjSelected(OBJ_YARD_PLACE_QUEEN);
        PlaceQueenInYard();
        UpdateYard();
        win_MakeObjUnselected(OBJ_YARD_PLACE_QUEEN);
        break;
    case OBJ_YARD_HELP:
        DoWinHelp(OBJ_YARD_HELP_PICTURE);
        break;
    }
}

void far ProcYardRibbonEvent(struct Event far *ev)
{
    int n;

    switch (ev->code) {
    case 0x2302:
        if (!win_IsWinOpen(WIN_YARD))
            win_Open(WIN_YARD);
        YardToMap();
        break;
    case 0x2303:
        if (!win_IsWinOpen(WIN_YARD))
            win_Open(WIN_YARD);
        if (YardMode < YARD_VIEW_STRATEGIC)
            SetYardMode(YardMode ^ 1);
        else
            SetYardMode(YARD_VIEW_YARD);
        break;
    case 0x2304:
        if (!win_IsWinOpen(WIN_YARD))
            win_Open(WIN_YARD);
        SetYardMode(YARD_VIEW_STRATEGIC);
        break;
    case 0x2305:
        if (!win_IsWinOpen(WIN_YARD))
            win_Open(WIN_YARD);
        SetYardMode(YARD_VIEW_GRAPHIC);
        break;
    case 0x2306:
        if (CurGameType != GAME_TYPE_FULL) {
            myBeginSound(SND_REJECT, 0, 0x7e);
            EditMessage(WindPromptStrs[PROMPT_FERTILIZE_FULL_ONLY], 180L, 1);
        } else {
            n = CastePopB[3] + CastePopB[4];
            if (MeType == 0x40 || MeType == 0x20)
                n--;
            if (n <= 0) {
                myBeginSound(SND_REJECT, 0, 0x7e);
                EditMessage(WindPromptStrs[PROMPT_NEED_REPRODUCTIVES], 180L, 1);
            } else {
                FlyAwayB = 200;
                EditMessage(WindPromptStrs[PROMPT_MATING_STARTED], 180L, 1);
            }
        }
        break;
    case 0x2307:
        if (!win_IsWinOpen(WIN_YARD))
            win_Open(WIN_YARD);
        win_MakeObjSelected(0x230a);
        win_MakeObjSelected(0x2307);
        PlaceQueenInYard();
        UpdateYard();
        win_MakeObjUnselected(0x2307);
        break;
    case 0x2308:
        DoWinHelp(0x2308);
        break;
    case 0x2309:
        LayDownQueenMode = 1;
        UpdateLayQueenModeDisplay();
        break;
    case 0x230a:
        LayDownQueenMode = 0;
        UpdateLayQueenModeDisplay();
        break;

    case 0x230b: case 0x230c: case 0x230d: case 0x230e:
    case 0x230f: case 0x2310: case 0x2311: case 0x2312:
        DoUserButton(ev->code, ev->code - 0x230b);
        break;
    case 0x2313: case 0x2314: case 0x2315: case 0x2316:
    case 0x2317: case 0x2318: case 0x2319:
        DoBookMark(ev->code - 0x2313);
        break;
    case 0x2324:
        if (win_IsPointInObj(&ev->where, 0x231f))
            DoHealthSetY(ev, 0x231f);
        else if (win_IsPointInObj(&ev->where, 0x2320))
            DoWarnSetB(ev, 0x2320);
        else
            DrawCastePopUp();
        break;
    }
}

extern int far CurYardPnt[2];
void far InvertPatch(int x, int y);

/*
 * Invert the current simulated patch's Yard polygon once and mark the cursor shown.
 */
void far DrawYardCursor(void)
{
    if (!cursorShown) {
        InvertPatch(CurYardPnt[0], CurYardPnt[1]);
        cursorShown = 1;
    }
}

/*
 * Invert the current simulated patch's Yard polygon again when shown and clear the cursor
 * flag.
 */
void far EraseYardCursor(void)
{
    if (cursorShown) {
        InvertPatch(CurYardPnt[0], CurYardPnt[1]);
        cursorShown = 0;
    }
}

#define MIN_HEIGHT (mapYsize * 64 < sz.y ? mapYsize * 64 : sz.y)
void far win_DrawYardWindow(int flags)
{
    extern Handle far mapBuf;
    struct Rect r;
    struct Pt origin;
    int height;
    struct Pt sz;
    void far *buf;

    if (flags & 1) {
        EraseYardCursor();
        newMapForce = 0;
        AllocateMapBuffer();
        if (yardDrawFlag) {
            buf = mem_Lock(mapBuf);
            if (YardMode != 0 && YardMode != 1) {
                win_GetObjRect(OBJ_YARD_MESSAGE, &r);
                origin.x = r.left;
                if (!(displayType & 1)) {
                    origin.y = r.bottom + 1;
                    if (displayType == 10)
                        gr_BitMapSize(&sz, 0x1b6c);
                    else {
                        gr_BitMapSize(&sz, 0x1b6c);
                        height = sz.y;
                        gr_BitMapSize(&sz, 0x1b6d);
                        height += sz.y;
                        gr_BitMapSize(&sz, 0x1b6e);
                        height += sz.y;
                        sz.y = height;
                    }
                    DoFastBitmap(origin.x, origin.y, mapXsize * 128, MIN_HEIGHT, buf, 0);
                } else {
                    origin.y = r.top;
                    gr_BitMapSize(&sz, PIC_YARD_DRAW_BACKGROUND);
                    DoFastMonoBitmap(origin.x, origin.y, mapXsize * 128, MIN_HEIGHT, buf);
                }
            } else {
                win_GetObjRect(OBJ_YARD_BACKGROUND, &r);
                origin.x = r.left;
                origin.y = r.top;
                gr_BitMapSize(&sz, YardMode + PIC_YARD_MODE_BACKGROUND_BASE);
                if (!(displayType & 1))
                    DoFastBitmap(origin.x, origin.y, mapXsize * 128, MIN_HEIGHT, buf, 0);
                else
                    DoFastMonoBitmap(origin.x, origin.y, mapXsize * 128, MIN_HEIGHT, buf);
            }
            mem_Unlock(mapBuf);
        }
    }
    if (flags & 2) {
        if (YardMode > 1) {
            ColonyUpdateFlag = 0;
            if (YardMode == 2)
                DrawSimColonies(YardMode);
            else
                DrawColonyBars(YardMode);
        }
        mapForce = newMapForce;
        DrawYardCursor();
    }
}

void far UpdateYardMessage(void)
{
    if (win_IsWinOpen(WIN_YARD))
        DrawAnimYardMessage();
}

void far DrawYardData(void)
{
    int popMax;
    int redHealth;
    int splitX;
    long maxPop;
    struct Rect rect;

    if (!win_IsWinOpen(0x2300))
        return;
    MSClipStart(win_hwnd[35]);

    popMax = 1;
    if (BpopT > popMax)
        popMax = BpopT;
    if (RpopT > popMax)
        popMax = RpopT;

    redHealth = RpopT == 0 ? 0 : HealthR;

    font_SetFont(3);
    win_PrintfAtObj(0x231b, "%-d", BpopT);
    win_PrintfAtObj(0x231c, "%-d", RpopT);
    font_SetFont(0);

    win_DrawHBar(0x231f, ((long)MeHealth << 16) / 100);
    win_DrawHBar(0x2320, ((long)HealthB << 16) / 100);

    maxPop = popMax;
    win_DrawHBar(0x2322, ((long)BpopT << 16) / maxPop);
    win_DrawHBar(0x2321, ((long)redHealth << 16) / 100);
    win_DrawHBar(0x2323, ((long)RpopT << 16) / maxPop);

    win_GetObjRect(0x2320, &rect);
    splitX = rect.left + (rect.right - rect.left) * BlkWarnHealth / 100;
    GInvBox(splitX, rect.top, splitX, rect.bottom);

    win_GetObjRect(0x231f, &rect);
    splitX = rect.left + (rect.right - rect.left) * MeWarnHealth / 100;
    GInvBox(splitX, rect.top, splitX, rect.bottom);

    win_PrintfAtObj(0x231a, "%d", QueenStorageB < 0 ? 0 : QueenStorageB);
    win_PrintfAtObj(0x231d, "%d", ColonyTotalBlack);
    win_PrintfAtObj(0x231e, "%d\0", ColonyTotalRed);

    MSClipEnd();
}

void far DrawYard(void)
{
    if (win_IsWinOpen(WIN_YARD)) {
        Draw_SimYard(YardMode, 1);
        yardDrawFlag = 0;
        UpdateWindow(YARD_HWND);
        yardDrawFlag = 1;
        DrawYardData();
    }
}

/*
 * Run the ordinary Yard redraw and its mode-dependent logical presentation effects.
 */
void far UpdateYard(void)
{
    DrawYard();
}

static signed char near kidX[12] = { 3, 3, 1, 0, 3, 0, 1, 4, 4, 3, 7, 2 };
static signed char near kidY[12] = { 2, 0, 2, 3, 2, 3, 2, 0, 2, 3, 2, 3 };
static signed char near kidStandX[4] = { 4, 5, 4, 6 };
static signed char near kidStandY[4] = { 0, 2, 0, 2 };
static signed char near kidMowX[12] = { 0, 3, 2, 1, 5, 0, 0, 0, 0, 0, 0, 0 };
static signed char near kidMowY[12] = { 1, 0, 1, 1, 0, 1, 1, 0, 1, 1, 0, 1 };

extern int near BoyX;
extern int near BoyY;
extern int near BoyFrame;

extern void far hanim_SetObjectPos(int x, int y, int pic, Handle h, int id, int pri);
extern int far hanim_AddAnimObject(Handle h, int x, int y, int pic, int pri);
extern int far GamePaused;
extern long far MacTickCount(void);
extern long far BoyMsgCnt;
extern int far BoyMessOn;
extern void far hanim_RemoveAnimObject(Handle h, int id, char far *name);
extern void far mem_Free(Handle h);
extern void far font_SetFont(int font);
extern Handle far MakeBalloon(char far *msg, int flags);
extern int far BoyMsgOffset;
extern char far * far * far BoyMsgs;

/*
 * Position the human sprite and rebuild its speech bitmap; while running, an expired Mac-
 * tick deadline clears saved BoyMessOn. No RNG is drawn here.
 */
void far DrawSimKid(void)
{
    int x, y;
    struct Pt sz;

    x = BoyX;
    y = BoyY;
    if (BoyFrame < 12) {
        x += kidX[BoyFrame];
        y += kidY[BoyFrame];
    } else if (BoyFrame < 24) {
        x += kidStandX[BoyFrame - 20];
        y += kidStandY[BoyFrame - 20];
    } else if (BoyFrame < 200) {
        x += kidMowX[BoyFrame - 100];
        y += kidMowY[BoyFrame - 100];
    }
    if (boyObject != -1)
        hanim_SetObjectPos(x, y, BoyFrame + PIC_YARD_HUMAN_FRAME_BASE, yardAnimHandle, boyObject, -1);
    else
        boyObject = hanim_AddAnimObject(yardAnimHandle, x, y, BoyFrame + PIC_YARD_HUMAN_FRAME_BASE, -1);
    if (GamePaused == GAME_RUNNING && MacTickCount() > BoyMsgCnt)
        BoyMessOn = 0;
    if (yardBalloonHandle != -1) {
        hanim_RemoveAnimObject(yardAnimHandle, yardBalloonHandle, "kidballoon\0");
        yardBalloonHandle = -1;
    }
    if (yardBalloon) {
        mem_Unlock(yardBalloon);
        mem_Free(yardBalloon);
        yardBalloon = 0;
    }
    if (BoyMessOn) {
        font_SetFont(2);
        yardBalloon = MakeBalloon(BoyMsgs[BoyMsgOffset], 0);
        font_SetFont(0);
        yardBalloonPtr = mem_Lock(yardBalloon);
        sz.y = yardBalloonPtr->height;
        x += 4;
        y = mapTileRect.top - sz.y + BoyY;
        if (yardBalloonHandle != -1)
            hanim_SetObjectPos(x, y, PIC_HUMAN_BALLOON_BUFFER, yardAnimHandle, yardBalloonHandle, 999);
        else
            yardBalloonHandle = hanim_AddAnimObject(yardAnimHandle, x, y, PIC_HUMAN_BALLOON_BUFFER, 999);
    }
}

static signed char near dogWalkX[12] = { 1, 0, 1, 2, 0, 1, 2, 2, 2, 1, 0, 1 };
static signed char near dogWalkY[12] = { 0, 1, 0, 1, 2, 1, 2, 0, 0, 1, 2, 1 };
static signed char near dogRunX[4] = { 2, 0, 2, 0 };
static signed char near dogRunY[4] = { 1, 1, 3, 3 };
static signed char near catWalkX[4] = { -10, -9, -10, -10 };
static signed char near catWalkY[4] = { -21, -19, -18, 0 };
static signed char near catJumpX[10] = { 0, 2, 4, 6, 8, 10, 12, 14, 16, 18 };
static signed char near catJumpY[10] = { 0, -16, -23, -24, -22, -18, -10, -10, -4, -2 };

extern int near DogX;
extern int near DogY;
extern int near ForSaleState;
extern int near DogFrame;

/*
 * Position the dog's current animation frame in Yard when ForSaleState is zero; movement
 * and bark decisions happen elsewhere.
 */
void far DrawDog(void)
{
    int x, y;

    x = DogX;
    y = DogY;
    if (ForSaleState == 0) {
        if (DogFrame < 12) {
            x += dogWalkX[DogFrame];
            y += dogWalkY[DogFrame];
        } else {
            x += dogRunX[DogFrame - 100];
            y += dogRunY[DogFrame - 100];
        }
        if (dogObject != -1)
            hanim_SetObjectPos(x, y, DogFrame + PIC_YARD_DOG_FRAME_BASE, yardAnimHandle, dogObject, -1);
        else
            dogObject = hanim_AddAnimObject(yardAnimHandle, x, y, DogFrame + PIC_YARD_DOG_FRAME_BASE, -1);
    }
}

extern int near BirdX;
extern int near BirdY;
extern int near BirdFrame;

/*
 * Position the bird's current frame in Yard from its saved location and frame offset; no
 * flight decision or RNG draw occurs here.
 */
void far DrawSimBird(void)
{
    int x, y;

    x = BirdX - 10;
    y = BirdY - 3;
    if (BirdFrame) {
        x++;
        y += 2;
    }
    if (birdObject != -1)
        hanim_SetObjectPos(x, y, BirdFrame + PIC_YARD_BIRD_FRAME_BASE, yardAnimHandle, birdObject, -1);
    else
        birdObject = hanim_AddAnimObject(yardAnimHandle, x, y, BirdFrame + PIC_YARD_BIRD_FRAME_BASE, -1);
}

extern int near CatX;
extern int near CatY;
extern int near CatFrame;

/*
 * Position the cat's current Yard animation frame from saved location/frame offsets;
 * walking/meow decisions occur in the simulation step.
 */
void far DrawSimCat(void)
{
    int x, y;

    x = CatX;
    y = CatY;
    if (CatFrame >= 10) {
        if (CatFrame < 20) {
            x += catWalkX[CatFrame - 10];
            y += catWalkY[CatFrame - 10];
        } else {
            x += catJumpX[CatFrame - 20];
            y += catJumpY[CatFrame - 20];
        }
    }
    if (catObject != -1)
        hanim_SetObjectPos(x, y, CatFrame + PIC_YARD_CAT_FRAME_BASE, yardAnimHandle, catObject, -1);
    else
        catObject = hanim_AddAnimObject(yardAnimHandle, x, y, CatFrame + PIC_YARD_CAT_FRAME_BASE, -1);
}

/*
 * Place or update the for-sale sign at the display-specific Yard position.
 */
void far DrawForSale(void)
{
    int x, y;

    x = 0xaa;
    y = 0xba;
    if (forSaleObject != -1)
        hanim_SetObjectPos(x, y, PIC_YARD_FOR_SALE, yardAnimHandle, forSaleObject, -1);
    else
        forSaleObject = hanim_AddAnimObject(yardAnimHandle, x, y, PIC_YARD_FOR_SALE, -1);
}

extern int near BoyHere;

/*
 * Position the parked or active mower sprite; while running with BoyHere 3/4, request
 * mower sound on every admitted draw, including frames that then remove the sprite. Audio
 * requests therefore depend on redraw cadence.
 */
void far DrawMower(void)
{
    int frame, x, y, h, v;

    frame = 0;
    if (BoyHere == 3 || BoyHere == 4) {
        if (GamePaused == GAME_RUNNING)
            myBeginSound(SND_MOWER, 0, 0x40);
        switch (BoyFrame) {
        case 0x67:
        case 0x68:
        case 0x69:
            frame = 1;
            break;
        case 0x6d:
        case 0x6e:
        case 0x6f:
            frame = 2;
            break;
        default:
            if (mowerObject != -1) {
                hanim_RemoveAnimObject(yardAnimHandle, mowerObject, "mower");
                mowerObject = -1;
            }
            return;
        }
    }
    if (frame == 0) {
        x = 0x62;
        y = 0xb5;
    } else {
        if (frame == 1) {
            x = BoyX + 0x13;
            y = BoyY + 0xf;
        } else {
            x = BoyX - 0xf;
            y = BoyY + 0xf;
        }
    }
    h = x;
    v = y;
    if (mowerObject != -1)
        hanim_SetObjectPos(h, v, frame + PIC_YARD_MOWER_FRAME_BASE, yardAnimHandle, mowerObject, -1);
    else
        mowerObject = hanim_AddAnimObject(yardAnimHandle, h, v, frame + PIC_YARD_MOWER_FRAME_BASE, -1);
}

void far DrawAnimYardMessage(void)
{
    if (!win_hwnd[35] || !win_IsWinOpen(WIN_YARD))
        return;
    MSClipStart(YARD_HWND);
    if (TickCount() > mapMessageRemoveTime) {
        editMessage = 0;
        mapMessage = 0;
        win_FillObjRect(0x1916, ConvColor(12));
    } else if (mapMessage) {
        font_SetFont(2);
        win_PrintfAtObj(0x1916, mapMessage);
        font_SetFont(0);
    } else
        win_FillObjRect(0x1916, ConvColor(12));
    MSClipEnd();
}

extern Handle far hanim_MakeAnimSet(void);
extern int near CatOn;
extern int near BirdOn;
extern int near RainOn;
extern void far hanim_RenderAnimSet(Handle h, int window, int x, int y,
                                     void far *buf, int width, int height);
void far DrawRain(void);
void far DrawSwarm(void);
void far DrawSimColonies(int mode);
void far DrawColonyBars(int mode);

void far Draw_SimYard(int mode, int force)
{
    extern Handle far mapBuf;
    int i;
    void far *buf;

    MSClipStart(YARD_HWND);
    EraseYardCursor();
    MSClipEnd();
    if (mode <= 1) {
        if (!yardAnimHandle) {
            yardAnimHandle = hanim_MakeAnimSet();
            memset(rainObjects, -1, 0x1e);
            memset(blackObjects, -1, 0x22);
            memset(redObjects, -1, 0x22);
            boyObject = -1;
            dogObject = -1;
            birdObject = -1;
            catObject = -1;
            mowerObject = -1;
            forSaleObject = -1;
            yardBalloonHandle = -1;
            yardMsgHandle = -1;
        }
        if (CatOn)
            DrawSimCat();
        else {
            if (catObject != -1) {
                hanim_RemoveAnimObject(yardAnimHandle, catObject, "cat");
                catObject = -1;
            }
        }
        myServiceSong();
        DrawDog();
        myServiceSong();
        if ((mode || BoyHere) && BoyFrame >= 0)
            DrawSimKid();
        else {
            if (boyObject != -1) {
                hanim_RemoveAnimObject(yardAnimHandle, boyObject, "boy");
                boyObject = -1;
            }
            if (yardBalloonHandle != -1) {
                hanim_RemoveAnimObject(yardAnimHandle, yardBalloonHandle, "balloon");
                yardBalloonHandle = -1;
                mem_Free(yardBalloon);
                yardBalloon = 0;
            }
        }
        myServiceSong();
        DrawMower();
        if (BirdOn)
            DrawSimBird();
        else if (birdObject != -1) {
            hanim_RemoveAnimObject(yardAnimHandle, birdObject, "bird");
            birdObject = -1;
        }
        if (ForSaleState)
            DrawForSale();
        myServiceSong();
        if (RainOn)
            DrawRain();
        else
            for (i = 0; i <= 14; i++)
                if (rainObjects[i] != -1) {
                    hanim_RemoveAnimObject(yardAnimHandle, rainObjects[i], "rain");
                    rainObjects[i] = -1;
                }
        myServiceSong();
        DrawSwarm();
        MSClipStart(YARD_HWND);
        DrawYardCursor();
        MSClipEnd();
        DrawAnimYardMessage();
        AllocateMapBuffer();
        buf = mem_Lock(mapBuf);
        hanim_RenderAnimSet(yardAnimHandle, WIN_YARD, mapTileRect.left, mapTileRect.top, buf, 512, 226);
        mem_Unlock(mapBuf);
        myServiceSong();
    } else {
        MSClipStart(YARD_HWND);
        DrawYardCursor();
        MSClipEnd();
        {
            struct Rect r;

            win_GetObjRect(OBJ_YARD_VIEWPORT, &r);
            InvalidateRect(YARD_HWND, &r, 0);
        }
        DrawAnimYardMessage();
    }
}

extern int far SRand1(int range);

/*
 * Choose 14 redraw-only drop positions, taking S(400) then S(150) for each, and update
 * their sprite objects. These 28 shared-S draws occur even while paused when the caller
 * admits drawing.
 */
void far DrawRain(void)
{
    int x, y, i;

    i = 14;
    while (i--) {
        x = SRand1(400) + 50;
        y = SRand1(150);
        if (rainObjects[i] != -1)
            hanim_SetObjectPos(x, y, PIC_YARD_RAIN, yardAnimHandle, rainObjects[i], 0x8000);
        else
            rainObjects[i] = hanim_AddAnimObject(yardAnimHandle, x, y, PIC_YARD_RAIN, 1000);
    }
}

extern int far MapMode;
extern int far SwarmCentY;
extern int far SwarmCentX;
extern int far SwarmCntB;
extern signed char far SwarmXB[];
extern signed char far SwarmYB[];
int far TooFar(int x, int y);
extern int far SRand16(void);
extern int far SwarmCntR;
extern int near QueenStorageR;
extern signed char far SwarmXR[];
extern signed char far SwarmYR[];

/*
 * With MapMode zero, write the saved swarm center and walk at most min(count, queen stock,
 * 16) offsets per color. Each particle takes two S(3) draws; out-of-range black offsets
 * first take two SRand16 draws, while red offsets reset to zero. Redraw cadence changes
 * saved offsets and S.
 */
void far DrawSwarm(void)
{
    int i, x, y;

    if (MapMode == MAP_MODE_YARD) {
        SwarmCentY = CurYardPnt[1] * 10 + 0x2e;
        SwarmCentX = CurYardPnt[0] * 28 - CurYardPnt[1] * 10 + 0xb2;
        for (i = 0; i < SwarmCntB; i++) {
            if (i >= 16 || QueenStorageB <= i)
                break;
            if (TooFar(SwarmXB[i], SwarmYB[i])) {
                SwarmXB[i] = SRand16() - 10;
                SwarmYB[i] = SRand16() - 10;
            }
            SwarmXB[i] += SRand1(3) - 1;
            x = SwarmXB[i] + SwarmCentX;
            SwarmYB[i] += SRand1(3) - 1;
            y = SwarmYB[i] + SwarmCentY;
            if (blackObjects[i] != -1)
                hanim_SetObjectPos(x, y, PIC_YARD_BLACK_SWARM, yardAnimHandle, blackObjects[i], -1);
            else
                blackObjects[i] = hanim_AddAnimObject(yardAnimHandle, x, y, PIC_YARD_BLACK_SWARM, -1);
        }
        for (; i < 16; i++)
            if (blackObjects[i] != -1) {
                hanim_RemoveAnimObject(yardAnimHandle, blackObjects[i], "bqueen");
                blackObjects[i] = -1;
            }
        for (i = 0; i < SwarmCntR; i++) {
            if (i >= 16 || QueenStorageR <= i)
                break;
            if (TooFar(SwarmXR[i], SwarmYR[i]))
                SwarmYR[i] = SwarmXR[i] = 0;
            SwarmXR[i] += SRand1(3) - 1;
            x = SwarmXR[i] + SwarmCentX;
            SwarmYR[i] += SRand1(3) - 1;
            y = SwarmYR[i] + SwarmCentY;
            if (redObjects[i] != -1)
                hanim_SetObjectPos(x, y, PIC_YARD_RED_SWARM, yardAnimHandle, redObjects[i], -1);
            else
                redObjects[i] = hanim_AddAnimObject(yardAnimHandle, x, y, PIC_YARD_RED_SWARM, -1);
        }
        for (; i < 16; i++)
            if (redObjects[i] != -1) {
                hanim_RemoveAnimObject(yardAnimHandle, redObjects[i], "rqueen");
                redObjects[i] = -1;
            }
    }
}

/*
 * Report whether either swarm offset lies outside the inclusive -15..15 range.
 */
int far TooFar(int x, int y)
{
    if (x > 15 || x < -15 || y > 15 || y < -15)
        return 1;
    return 0;
}

extern void far clip_SetWin(int win);
extern void far clip_Push(void);
extern void far TrapFill(struct Pt far *pts, int a, int b);
extern void far clip_Pop(void);

extern unsigned char far YMapPopR[12][16];
extern unsigned char far YMapPopB[12][16];

extern void far GRectFill(struct Rect far *rect, int color);
extern int far YMapPnt[2];

extern void far XferPatch(void);
void far InvertPatch(int x, int y)
{
    struct Pt pts[4];
    int i, v, h;

    clip_Push();
    clip_SetWin(WIN_YARD);
    if (YardMode < 2) {
        int col = x * 28;
        int row = y * 10;
        h = col - row - 1;
    } else {
        int col = x * 28;
        int row = y * 10;
        h = col - row;
    }
    v = y * 10;
    h += mapTileRect.left;
    v += mapTileRect.top;
    for (i = 0; i < 4; i++) {
        pts[i].x = patchRgn[i * 2] + h;
        pts[i].y = patchRgn[i * 2 + 1] + v;
    }
    TrapFill(pts, -1, -1);
    clip_Pop();
}

static int near fillColors[4] = { 15, 31, 35, 72 };
static int near edgeColors[4] = { 15, 19, 35, 72 };

/*
 * Paint all 12 by 16 patch polygons in strategic mode from black/red colony presence;
 * colors distinguish empty, black, red and shared patches.
 */
void far DrawSimColonies(int mode)
{
    struct Pt pts[4];
    int x, y, i, c, color, h, v;

    if (mode == 2)
        for (x = 0; x < 12; x++) {
            for (y = 0; y < 16; y++) {
                c = YMapPopR[x][y];
                if (YMapPopB[x][y] == 0)
                    color = c == 0 ? 3 : 2;
                else
                    color = c != 0;
                h = x * 28 - y * 10;
                v = y * 10;
                h += mapTileRect.left;
                v += mapTileRect.top;
                for (i = 0; i < 4; i++) {
                    pts[i].x = patchRgn2[i * 2] + h;
                    pts[i].y = patchRgn2[i * 2 + 1] + v;
                }
                TrapFill(pts, ConvColor(fillColors[color]), ConvColor(edgeColors[color]));
            }
            myServiceSong();
        }
}

/*
 * Paint per-patch black/red population bars with heights derived from (population+3)/4.
 */
void far DrawColonyBars(int mode)
{
    struct Rect r;
    int x, y, h, l, t;
    for (x = 0; x < 12; x++) {
        for (y = 0; y < 16; y++) {
            h = (YMapPopB[x][y] + 3) >> 2;
            if (h > 0) {
                l = (x + 6) * 28 + mapTileRect.left;
                l -= y * 10;
                t = y * 10 + mapTileRect.top + 0x47;
                r.left = l;
                r.bottom = t;
                r.top = t - h;
                r.right = l + 9;
                GRectFill(&r, ConvColor(15));
            }
            h = (YMapPopR[x][y] + 3) >> 2;
            if (h > 0) {
                l = (x + 6) * 28 + mapTileRect.left;
                l -= y * 10;
                l += 12;
                t = y * 10 + mapTileRect.top + 0x47;
                r.left = l;
                r.bottom = t;
                r.top = t - h;
                r.right = l + 9;
                GRectFill(&r, ConvColor(3) | 0x20);
            }
        }
        myServiceSong();
    }
}

/*
 * Convert a Yard click to a bounded patch selection and store YMapPnt; double click
 * attempts XferPatch, which may regenerate simulation state.
 */
void far YardArea(struct Event far *ev)
{
    int x, y;
    int px, py, col, row;

    py = ev->where.y;
    px = ev->where.x;
    py -= mapTileRect.top;
    px -= mapTileRect.left;
    row = py - patchRgn[1];
    y = row / 10;
    col = y * 10;
    col += px;
    col -= patchRgn[0];
    x = col / 28;
    if (x < 0)
        return;
    if (x >= 12)
        return;
    if (y < 0)
        return;
    if (y >= 16)
        return;

    UpdateWindow(YARD_HWND);
    MSClipStart(YARD_HWND);
    EraseYardCursor();
    MSClipEnd();
    YMapPnt[0] = x;
    YMapPnt[1] = y;
    if (ev->modifiers & 0x60)
        XferPatch();
    MSClipStart(YARD_HWND);
    DrawYardCursor();
    MSClipEnd();
}

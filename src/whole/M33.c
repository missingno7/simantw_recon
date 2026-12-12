/* SIMANT_MODULE - view_commands. Constants from DOS ID headers. */
#define WIN_MAP 0x100
#define OBJ_MAP_BLACK_NEST_SCENT (WIN_MAP | 0x9)
#define OBJ_MAP_BLACK_TRAIL_SCENT (WIN_MAP | 0xa)
#define OBJ_MAP_RED_NEST_SCENT (WIN_MAP | 0xc)
#define OBJ_MAP_RED_TRAIL_SCENT (WIN_MAP | 0xd)
#define OBJ_MAP_ALARM_SCENT (WIN_MAP | 0xb)
#define MAP_MODE_BLACK_NEST_SCENT 4
#define MAP_MODE_ALARM_SCENT 8
#define MAP_MODE_SURFACE 1
#define MAP_MODE_YARD 0
#define MAP_MODE_BLACK_TRAIL_SCENT 5
#define MAP_MODE_RED_NEST_SCENT 6
#define MAP_MODE_RED_TRAIL_SCENT 7
#define MAP_PLANE_SURFACE 1
#define MAP_MODE_BLACK_NEST 2
#define MAP_MODE_RED_NEST 3
#define WIN_YARD 0x1900
#define OBJ_YARD_YARD_HOUSE (WIN_YARD | 0x8)
#define OBJ_YARD_STRATEGIC (WIN_YARD | 0x9)
#define OBJ_YARD_GRAPHIC (WIN_YARD | 0xa)
#define YARD_VIEW_RESTORE_MAP 4
#define YARD_VIEW_YARD 0
#define YARD_VIEW_HOUSE 1
#define OBJ_YARD_BACKGROUND (WIN_YARD | 0x3)
#define OBJ_YARD_AUX_BITMAP (WIN_YARD | 0xf)
#define OBJ_YARD_VIEWPORT (WIN_YARD | 0x2)
#define OBJ_YARD_MESSAGE (WIN_YARD | 0x14)
#define PIC_YARD_DRAW_BACKGROUND 0x1b5a
#define PIC_YARD_MODE_BACKGROUND_BASE 0x1b58
#define MAP_PLANE_YARD 0
#define MAP_PLANE_BLACK_NEST 2
#define MAP_PLANE_RED_NEST 3
#define GAME_TYPE_EXPERIMENT 3
#define SND_REJECT 0x1
#define GAME_TYPE_FULL 2
#define PIC_NONE 0x0
#define STR_TRANSFER_FULL_GAME_ONLY 0x2710
#define STR_TRANSFER_POPULATION_TOO_LOW 0x2712
#define STR_NO_BLACK_COLONY 0x2714
#define SONG_PATCH_TRANSFER 0x2afa
#define STR_TRANSFER_TO_YARD 0x2716
#define STR_TRANSFER_TO_HOUSE 0x2717
#define PROMPT_PLACE_QUEEN_FULL_ONLY 16
#define PROMPT_NO_NEW_QUEENS 7
#define PROMPT_PLACE_QUEEN 8
#define SONG_RETURN_TO_ANT 0x2afb
#define PROMPT_COLONY_STARTED 9
#define PROMPT_OUT_OF_BOUNDS 10
#define SND_ACCEPT 0x2
#define STR_GLEN_CAMPBELL_RIDDLE 0x2726
#define STR_ELVIS_MINUS_TWO 0x2728

extern int far ListIndexA;
extern int far CommandKey;
extern void far AddBlackAnts(int count);
extern void far AddRedAnts(int count);
extern void far FullCount(void);

/*
 * Add surface ants of the selected color in batches of 32 or up to the 1,000-entry limit,
 * then recount populations; ant creation draws occur in the callees.
 */
void far AddSomeAnts(int kind)
{
    int count;

    count = ListIndexA;
    if (count < 1000) {
        if (CommandKey == 1) {
            if (kind == 1)
                AddBlackAnts(1000 - count);
            else
                AddRedAnts(1000 - count);
        } else if (kind == 1) {
            AddBlackAnts(0x20);
        } else {
            AddRedAnts(0x20);
        }
    }
    FullCount();
}

extern void far CompactListA(void);
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) AlistT[];
extern void far DeadAntHere(int x, int y, int type);
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) AlistY[];
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) AlistX[];
extern int far IsItYellow(int level, int x, int y);

/*
 * Remove up to 51 surface list entries of the selected color, protecting the yellow ant on
 * the red branch, then compact and recount.
 */
void far KillSomeAnts(int mode)
{
    int i;
    int n;
    int type;

    CompactListA();
    FullCount();
    n = 0;
    for (i = ListIndexA - 1; i >= 0; i--) {
        type = AlistT[i];
        if (mode == 1) {
            if (!(type & 0x80)) {
                DeadAntHere(AlistX[i], AlistY[i], 0);
                AlistT[i] = 0;
                if (++n > 50)
                    break;
            }
        } else {
            if (type & 0x80) {
                if (!IsItYellow(1, AlistX[i], AlistY[i])) {
                    DeadAntHere(AlistX[i], AlistY[i], 1);
                    AlistT[i] = 0;
                    if (++n > 50)
                        break;
                }
            }
        }
    }
    CompactListA();
    FullCount();
}

extern unsigned char near MapA[128][64];
extern int far IsItFood(int tile);
extern int far SRand16(void);
extern int far FoodA;

/*
 * Replace each surface food tile with one S SRand16 ground variant and reset the saved
 * surface food counter.
 */
void far SubtractFood(void)
{
    int row, column;

    for (row = 0; row < 0x80; row++)
        for (column = 0; column < 0x40; column++)
            if (IsItFood(MapA[row][column]) == 1)
                MapA[row][column] = SRand16();
    FoodA = 0;
}

extern int far CurEditMode;

/* Stored plane-derived value; direct DOS uses only set and serialize it. */
void far SetEditMode(int value)
{
    CurEditMode = value;
}

struct Rect { int left, top, right, bottom; };
typedef struct Point { int x, y; } Point;
extern int near win_hwnd[];
extern int near ribbonBarWnd;
extern int far win_IsWinOpen(int win);
extern void far win_SetGroupSelectedObj(int win, int group, int obj);
extern void far clip_Push(void);
extern void far clip_SetWin(int win);
extern void far clip_Pop(void);

static int ribbonScent[5] = { 0x220b, 0x220c, 0x220e, 0x220f, 0x220d };
static int mapScent[5] = { OBJ_MAP_BLACK_NEST_SCENT, OBJ_MAP_BLACK_TRAIL_SCENT, OBJ_MAP_RED_NEST_SCENT, OBJ_MAP_RED_TRAIL_SCENT, OBJ_MAP_ALARM_SCENT };

extern int far MapMode;
extern int near YardMode;
void far SetYardMode(int newMode);
extern int near MapPlane;
void far SetMapPlane(int plane);
extern void far SetMapTitle(void);
extern void far win_MakeObjSelected(int obj);
extern void far win_MakeGroupUnselected(int win, int group);

/*
 * Select the saved map rendering mode; selecting the active scent again returns to
 * surface. Scent modes force the surface plane and update button/title state.
 */
void far SetMapModeAnt(int mode)
{
    if (MapMode == mode && mode >= MAP_MODE_BLACK_NEST_SCENT && mode <= MAP_MODE_ALARM_SCENT)
        mode = MAP_MODE_SURFACE;
    switch (mode) {
    case MAP_MODE_YARD:
        if (MapMode != MAP_MODE_YARD) {
            MapMode = mode;
            SetYardMode(YardMode);
        }
        break;
    case MAP_MODE_BLACK_NEST_SCENT:
    case MAP_MODE_BLACK_TRAIL_SCENT:
    case MAP_MODE_RED_NEST_SCENT:
    case MAP_MODE_RED_TRAIL_SCENT:
    case MAP_MODE_ALARM_SCENT:
        if (MapPlane != MAP_PLANE_SURFACE)
            SetMapPlane(MAP_PLANE_SURFACE);
    case MAP_MODE_SURFACE:
    case MAP_MODE_BLACK_NEST:
    case MAP_MODE_RED_NEST:
        MapMode = mode;
        SetMapTitle();
        if (win_IsWinOpen(WIN_MAP)) {
            clip_Push();
            clip_SetWin(WIN_MAP);
        }
        if (win_hwnd[34]) {
            if (mode >= MAP_MODE_BLACK_NEST_SCENT && mode <= MAP_MODE_ALARM_SCENT)
                win_SetGroupSelectedObj(0x2200, 1, ribbonScent[mode - MAP_MODE_BLACK_NEST_SCENT]);
            else
                win_MakeGroupUnselected(0x2200, 1);
        } else {
            if (mode >= MAP_MODE_BLACK_NEST_SCENT && mode <= MAP_MODE_ALARM_SCENT)
                win_MakeObjSelected(mapScent[mode - MAP_MODE_BLACK_NEST_SCENT]);
            else
                win_MakeGroupUnselected(WIN_MAP, 2);
        }
        if (win_IsWinOpen(WIN_MAP))
            clip_Pop();
        break;
    }
}

static int ribbonYard[4] = { 0x2303, 0x2303, 0x2304, 0x2305 };
static int yardButton[4] = { OBJ_YARD_YARD_HOUSE, OBJ_YARD_YARD_HOUSE, OBJ_YARD_STRATEGIC, OBJ_YARD_GRAPHIC };

extern int near OldMapPlane;
extern void far win_LockWin(int win);
extern void far win_MakeObjInvisible(int obj);
extern void far win_UnlockWin(int win);
extern void far win_YardClosed(void far *buffer, int render);
extern void far win_MakeObjVisible(int obj);
extern void far win_SetObjBitmap(int obj, int bitmap);
extern void far win_Swap(int from, int to);
extern void far DrawYard(void);

extern unsigned char near displayType;
extern unsigned int far mapBuf;
extern int far mapXsize, mapYsize;
extern void far AllocateMapBuffer(void);
extern void far * far mem_Lock(unsigned int handle);
extern int far mem_Unlock(unsigned int handle);
extern void far win_MakeObjSelectable(int obj);
extern void far win_GetObjRect(int obj, struct Rect far *r);
extern void far gr_BitMapSize(Point far *size, int bitmap);
extern void far DrawBitMapToBuffer(void far *buffer, int x, int y, int height,
                                    int width, int bitmap, int far *h, int far *w);
extern void far pascal InvalidateRect(int window, struct Rect far *rect, int erase);
extern void far pascal UpdateWindow(int window);

#define MinHeight(h) ((mapYsize * 64 < (h)) ? mapYsize * 64 : (h))
#define MapWidth (mapXsize * 128)

void far SetYardMode(int newMode)
{
    void far *buffer;
    int backH, backW, h, w, yardH, yardW;
    Point size;
    struct Rect rect;

    if (newMode == YARD_VIEW_RESTORE_MAP) {
        SetMapPlane(OldMapPlane);
    } else {
        AllocateMapBuffer();
        buffer = mem_Lock(mapBuf);
        if (newMode != YARD_VIEW_YARD && newMode != YARD_VIEW_HOUSE) {
            YardMode = newMode;
            win_LockWin(WIN_YARD);
            win_MakeObjInvisible(OBJ_YARD_BACKGROUND);
            win_MakeObjInvisible(OBJ_YARD_AUX_BITMAP);
            win_UnlockWin(WIN_YARD);
            win_MakeObjSelectable(OBJ_YARD_VIEWPORT);
            win_YardClosed(buffer, 0);
            if (displayType & 1) {
                win_MakeObjInvisible(OBJ_YARD_MESSAGE);
                gr_BitMapSize(&size, PIC_YARD_DRAW_BACKGROUND);
                DrawBitMapToBuffer(buffer, 0, 0, MinHeight(size.y), MapWidth,
                                   PIC_YARD_DRAW_BACKGROUND, &backH, &backW);
            } else {
                int height, y;
                win_MakeObjVisible(OBJ_YARD_MESSAGE);
                if (displayType != 10 && displayType != 9) {
                    gr_BitMapSize(&size, 0x1b6c);
                    height = size.y;
                    gr_BitMapSize(&size, 0x1b6d);
                    height += size.y;
                    gr_BitMapSize(&size, 0x1b6e);
                    height += size.y;
                    DrawBitMapToBuffer(buffer, 0, 0, MinHeight(height), MapWidth, 0x1b6e, &h, &w);
                    y = h;
                    DrawBitMapToBuffer(buffer, 0, y, MinHeight(height), MapWidth, 0x1b6d, &h, &w);
                    y += h;
                    DrawBitMapToBuffer(buffer, 0, y, MinHeight(height), MapWidth, 0x1b6c, &h, &w);
                } else {
                    gr_BitMapSize(&size, 0x1b6c);
                    DrawBitMapToBuffer(buffer, 0, 0, MinHeight(size.y), MapWidth, 0x1b6c, &h, &w);
                }
            }
        } else {
            int bitmap;
            YardMode = newMode;
            win_LockWin(WIN_YARD);
            win_MakeObjInvisible(OBJ_YARD_BACKGROUND);
            win_MakeObjInvisible(OBJ_YARD_AUX_BITMAP);
            win_MakeObjSelectable(OBJ_YARD_VIEWPORT);
            win_MakeObjInvisible(OBJ_YARD_MESSAGE);
            win_UnlockWin(WIN_YARD);
            win_YardClosed(buffer, 1);
            bitmap = newMode + PIC_YARD_MODE_BACKGROUND_BASE;
            win_SetObjBitmap(OBJ_YARD_BACKGROUND, bitmap);
            gr_BitMapSize(&size, bitmap);
            DrawBitMapToBuffer(buffer, 0, 0, MinHeight(size.y), MapWidth, bitmap, &yardH, &yardW);
            if (displayType == 10)
                DrawBitMapToBuffer(buffer, yardW - 1, 0, MinHeight(size.y), MapWidth, 0x1b5a, &yardH, &yardW);
            else
                DrawBitMapToBuffer(buffer, yardW - 1, 0, MinHeight(size.y), MapWidth, 0x1b5b, &yardH, &yardW);
        }
        mem_Unlock(mapBuf);
        if (!win_IsWinOpen(WIN_YARD) && win_IsWinOpen(WIN_MAP))
            win_Swap(WIN_MAP, WIN_YARD);
        win_GetObjRect(OBJ_YARD_BACKGROUND, &rect);
        rect.right = rect.left + 512;
        rect.bottom = rect.top + 226;
        InvalidateRect(win_hwnd[25], &rect, 0);
        UpdateWindow(win_hwnd[25]);
        clip_Push();
        clip_SetWin(WIN_YARD);
        if (ribbonBarWnd)
            win_MakeObjSelected(ribbonYard[YardMode]);
        else
            win_MakeObjSelected(yardButton[YardMode]);
        clip_Pop();
        DrawYard();
    }
    SetMapTitle();
}

extern void far DrawMap(void);
extern int far EditRows;
extern int far EditColumns;
extern void far InvalEuMap(int left, int top, int right, int bottom);
extern int far hScrollMax;
extern int far CenterEdit(int x, int y);
extern void far UpdateEdit(void);
extern Point far CurYardPnt;
extern Point far YMapPnt;
extern void far clip_Off(void);

/*
 * Store the logical plane, bound horizontal scrolling, center the Edit camera or select
 * the current yard patch, and synchronize view buttons. Edit updates can run presentation-
 * coupled logical effects.
 */
void far SetMapPlaneLocation(int plane, int x, int y)
{
    int win, obj, ribbon;

    if (plane != MAP_PLANE_YARD)
        InvalEuMap(0, 0, EditColumns, EditRows);
    else
        OldMapPlane = MapPlane;
    MapPlane = plane;
    if (plane == MAP_PLANE_SURFACE)
        hScrollMax = 0x80 - EditColumns;
    else
        hScrollMax = 0x40 - EditColumns;
    if (MapPlane != MAP_PLANE_YARD) {
        if (CenterEdit(x, y))
            UpdateEdit();
        if (win_IsWinOpen(WIN_MAP))
            DrawMap();
    } else {
        YMapPnt = CurYardPnt;
    }
    SetMapModeAnt(MapPlane);

    ribbon = 0;
    obj = 0;
    win = 0;

    switch (MapPlane) {
    case 0:
        if (ribbonBarWnd == 0)
            obj = 0x105;
        break;
    case 1:
        if (ribbonBarWnd != 0)
            ribbon = 0x2205;
        else {
            win = 8;
            obj = 0x106;
        }
        break;
    case 2:
        if (ribbonBarWnd != 0)
            ribbon = 0x2203;
        else {
            win = 9;
            obj = 0x107;
        }
        break;
    case 3:
        if (ribbonBarWnd != 0)
            ribbon = 0x2204;
        else {
            win = 0xa;
            obj = 0x108;
        }
        break;
    }

    if (win != 0) {
        clip_SetWin(0);
        win_MakeObjSelected(win);
        clip_Off();
    }
    if (ribbon != 0) {
        clip_SetWin(0);
        win_MakeObjSelected(ribbon);
        clip_Off();
    }
    if (obj == 0)
        return;
    clip_SetWin(0x100);
    win_MakeObjSelected(obj);
    if (ribbonBarWnd != 0)
        win_MakeGroupUnselected(0x2300, 2);
    else
        win_MakeGroupUnselected(0x100, 2);
    clip_Off();
}

extern int far UDMapFlip;
extern void far MSClipStart(int window);
extern void far MSClipEnd(void);
extern void far EraseMapCursor(void);
extern void far DrawMapCursor(void);

void far GotoMapPoint(int plane, int x, int y)
{
    if (win_IsWinOpen(0x100)) {
        MSClipStart(win_hwnd[1]);
        EraseMapCursor();
        MSClipEnd();
    }
    if (plane == MapPlane && plane > 0) {
        if (CenterEdit(x, y))
            UpdateEdit();
        UDMapFlip = 0;
    } else {
        SetMapPlaneLocation(plane, x, y);
        if (win_IsWinOpen(0x100))
            DrawMap();
    }
    if (win_IsWinOpen(0x100)) {
        MSClipStart(win_hwnd[1]);
        DrawMapCursor();
        MSClipEnd();
    }
}

extern int far MapPlane2EditTab[];
extern Point far AMapPnt;
extern Point far BMapPnt;
extern Point far RMapPnt;

/*
 * Restore the selected plane's saved camera and edit mode, then update views. Entering
 * Yard stores OldMapPlane twice through SetMapPlaneLocation, leaving it zero.
 */
void far SetMapPlane(int plane)
{
    Point pt;

    if (plane != MAP_PLANE_YARD)
        InvalEuMap(0, 0, EditColumns, EditRows);
    else
        OldMapPlane = MapPlane;
    MapPlane = plane;
    if (plane == MAP_PLANE_SURFACE)
        hScrollMax = 0x80 - EditColumns;
    else
        hScrollMax = 0x40 - EditColumns;
    SetEditMode(MapPlane2EditTab[MapPlane]);
    switch (MapPlane) {
    case MAP_PLANE_YARD:
        pt = YMapPnt;
        break;
    case MAP_PLANE_SURFACE:
        pt = AMapPnt;
        break;
    case MAP_PLANE_BLACK_NEST:
        pt = BMapPnt;
        break;
    case MAP_PLANE_RED_NEST:
        pt = RMapPnt;
        break;
    }
    SetMapPlaneLocation(plane, pt.x, pt.y);
    if (MapPlane != MAP_PLANE_YARD) {
        if (CenterEdit(pt.x, pt.y))
            UpdateEdit();
        if (win_IsWinOpen(WIN_MAP))
            DrawMap();
    }
    SetMapModeAnt(MapPlane);
    UpdateEdit();
}

extern int far LessonTemp;
extern int near MePlane;
extern int near MeLocY;
extern int near MeLocX;

/*
 * Mark the tutorial observation and center Edit on the player, switching planes if needed.
 */
void far CenterAnt(void)
{
    if (win_IsWinOpen(0x100)) {
        MSClipStart(win_hwnd[1]);
        EraseMapCursor();
        MSClipEnd();
    }
    LessonTemp = 1;
    if (MePlane != MapPlane)
        SetMapPlane(MePlane);
    if (CenterEdit(MeLocX, MeLocY))
        UpdateEdit();
    if (win_IsWinOpen(0x100)) {
        MSClipStart(win_hwnd[1]);
        DrawMapCursor();
        MSClipEnd();
    }
}

extern int far CurGameType;
extern void far myBeginSound(int a, int b, int c);

/*
 * Mark the tutorial observation and focus the player's tile; reject this action in
 * Experimental mode.
 */
void far GotoMyAnt(void)
{
    LessonTemp = 1;
    if (CurGameType == GAME_TYPE_EXPERIMENT)
        myBeginSound(SND_REJECT, 0, 0x7e);
    else
        GotoMapPoint(MePlane, MeLocX, MeLocY);
}

extern int far SpidOn;
extern int near SpidY;
extern int near SpidX;

/*
 * Focus the surface camera on the live spider's fixed-point position, or sound rejection
 * when it is absent.
 */
void far GotoSpider(void)
{
    if (SpidOn == 0)
        myBeginSound(SND_REJECT, 0, 0x7e);
    else
        GotoMapPoint(MAP_PLANE_SURFACE, SpidX >> 4, SpidY >> 4);
}

extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) BlistT[];
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) BlistX[];
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) BlistY[];
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) RlistT[];
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) RlistX[];
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) RlistY[];
extern int near MeType;

/* Search all three planes for a queen matching the colony and caste. */
void far GotoQueen(int type)
{
    int i;

    for (i = 0; i < 500; i++)
        if ((BlistT[i] & 0xf8) == type) {
            GotoMapPoint(MAP_PLANE_BLACK_NEST, BlistX[i], BlistY[i]);
            return;
        }
    for (i = 0; i < 1000; i++)
        if ((AlistT[i] & 0xf8) == type) {
            GotoMapPoint(MAP_PLANE_SURFACE, AlistX[i], AlistY[i]);
            return;
        }
    for (i = 0; i < 500; i++)
        if ((RlistT[i] & 0xf8) == type) {
            GotoMapPoint(MAP_PLANE_RED_NEST, RlistX[i], RlistY[i]);
            return;
        }
}

void far GotoBQueen(void)
{
    if (MeType == 0x60)
        GotoMapPoint(MePlane, MeLocX, MeLocY);
    else
        GotoQueen(0x60);
}

void far GotoRQueen(void)
{
    GotoQueen(0xe0);
}

extern void far ClearBookmarks(void);
extern int near ColonyTotalBlack;
extern int near BpopT;
extern void far PictStrnDialog(int a, int b, int c);
extern unsigned char far YMapPopB[][16];
extern int far MeNestStarted;
extern void far myBeginSong(int id, int arg);
extern int far JustXfered;
extern int near QueenStorageB;
extern int near QueenStorageR;
extern int far SwarmCntB;
extern int far SwarmCntR;
extern void far InvalQueenStorageDisp(void);
extern int __based(__segname("SIMANT_DATA_GROUP")) YMapSeeds[][12];
extern unsigned char far YMapPopR[][16];
extern void far RandWorld(unsigned seed, int blackSize, int redSize, int x, int y);
extern int near HealthR;

/*
 * Validate a Full Game colony transfer, select the patch, clear queen/swarm stocks and
 * regenerate its world from the saved patch seed/populations. RandWorld supplies the RNG
 * and simulation changes.
 */
void far XferPatch(void)
{
    int x, y;

    y = YMapPnt.y;
    x = YMapPnt.x;
    if (x == CurYardPnt.x && CurYardPnt.y == y)
        return;
    if (CurGameType != GAME_TYPE_FULL) {
        myBeginSound(SND_REJECT, 0, 0x7e);
        PictStrnDialog(PIC_NONE, STR_TRANSFER_FULL_GAME_ONLY, 1);
    } else if (ColonyTotalBlack <= 1 && BpopT <= 1) {
        myBeginSound(SND_REJECT, 0, 0x7e);
        PictStrnDialog(PIC_NONE, STR_TRANSFER_POPULATION_TOO_LOW, 1);
    } else if (YMapPopB[x][y] < 1 && (MeType != 0x40 || MeNestStarted != 0)) {
        myBeginSound(SND_REJECT, 0, 0x7e);
        PictStrnDialog(PIC_NONE, STR_NO_BLACK_COLONY, 1);
    } else {
        myBeginSong(SONG_PATCH_TRANSFER, 0x7e);
        CurYardPnt.x = x;
        CurYardPnt.y = y;
        DrawMap();
        JustXfered = 1;
        QueenStorageB = 0;
        QueenStorageR = 0;
        SwarmCntB = 0;
        SwarmCntR = 0;
        InvalQueenStorageDisp();
        MeNestStarted = 1;
        RandWorld(YMapSeeds[y][x], YMapPopB[x][y], YMapPopR[x][y], x, y);
        if (YMapPopR[x][y] == 0)
            HealthR = 0;
        ClearBookmarks();
        if ((x << 4) + y > 0x24)
            PictStrnDialog(PIC_NONE, STR_TRANSFER_TO_YARD, 0);
        else
            PictStrnDialog(PIC_NONE, STR_TRANSFER_TO_HOUSE, 0);
    }
}

struct Event { unsigned int header[4]; Point pt; unsigned int code, flags; };
extern void far StopSimulation(void);
extern void far RestartSimulation(void);
extern void far win_FlushEvents(void);
extern int far pascal ScreenToClient(int window, Point far *pt);
extern int far pascal GetAsyncKeyState(unsigned int key);
extern char far * far * far WindPromptStrs;
extern void far EditMessage(char far *, long, int);
extern int far LayDownQueenMode;
extern int far win_GetEvent(struct Event far *);
extern void far GetMousePos(Point far *);
extern int far win_IsWinInFront(int);
extern Point far patchRgn[4];
extern struct Rect far mapTileRect;
extern void far InvertPatch(int, int);
extern int far BColoniesStarted;
extern int far ColonyUpdateFlag;
extern void far MakeDMap(int);
extern void far UpdateYard(void);
extern void far myDelay(long);

/*
 * Interactively spend stored black queens to seed yard colonies within three patches of
 * the current one; update selection, populations, started count and colony redraw flag.
 * Redraws can advance presentation-coupled RNG.
 */
void far PlaceQueenInYard(void)
{
    int x, y;
    int lastX, lastY;
    int patchX, patchY;
    int done;
    Point pt;
    struct Rect r;
    struct Event ev;

    patchX = -1;
    if (QueenStorageB < 1) {
        myBeginSound(SND_REJECT, 0, 0x7e);
        if (CurGameType != GAME_TYPE_FULL)
            EditMessage(WindPromptStrs[PROMPT_PLACE_QUEEN_FULL_ONLY], 180L, 1);
        else
            EditMessage(WindPromptStrs[PROMPT_NO_NEW_QUEENS], 180L, 1);
        return;
    }
    if (LayDownQueenMode == 1)
        LayDownQueenMode = 0;
    r.left = CurYardPnt.x - 3;
    r.right = CurYardPnt.x + 3;
    r.top = CurYardPnt.y - 3;
    r.bottom = CurYardPnt.y + 3;
    if (r.left < 0)
        r.left = 0;
    else
        if (r.left > 11)
            r.left = 11;
    if (r.right < 0)
        r.right = 0;
    else
        if (r.right > 11)
            r.right = 11;
    if (r.top < 0)
        r.top = 0;
    else
        if (r.top > 15)
            r.top = 15;
    if (r.bottom < 0)
        r.bottom = 0;
    else
        if (r.bottom > 15)
            r.bottom = 15;
    StopSimulation();
    win_FlushEvents();
    do {
        EditMessage(WindPromptStrs[PROMPT_PLACE_QUEEN], -2L, 1);
        lastY = lastX = -1;
        done = 0;
        while (!done) {
            if (win_GetEvent(&ev) && ev.code == OBJ_YARD_VIEWPORT) {
                pt = ev.pt;
                done = 1;
            } else {
                GetMousePos(&pt);
                ScreenToClient(win_hwnd[25], &pt);
            }
            if (!win_IsWinInFront(WIN_YARD))
                goto out;
            y = pt.y - mapTileRect.top;
            x = pt.x - mapTileRect.left;
            y = (y - patchRgn[0].y) / 10;
            x = (y * 10 - patchRgn[0].x + x) / 28;
            if (lastX != x || lastY != y) {
                lastX = x;
                lastY = y;
                if (patchX != -1) {
                    MSClipStart(win_hwnd[25]);
                    InvertPatch(patchX, patchY);
                    MSClipEnd();
                    patchX = -1;
                }
                if (r.left <= x && r.right >= x && y >= r.top && y <= r.bottom) {
                    if (CurYardPnt.x != x || CurYardPnt.y != y) {
                        MSClipStart(win_hwnd[25]);
                        InvertPatch(x, y);
                        MSClipEnd();
                        patchX = x;
                        patchY = y;
                    }
                    YMapPnt.x = x;
                    YMapPnt.y = y;
                }
            }
        }
        if (patchX != -1) {
            MSClipStart(win_hwnd[25]);
            InvertPatch(patchX, patchY);
            MSClipEnd();
            patchX = -1;
        }
        if (r.left <= x && r.right >= x && y >= r.top && y <= r.bottom) {
            myBeginSong(SONG_RETURN_TO_ANT, 0x7e);
            QueenStorageB--;
            YMapPopB[x][y]++;
            BColoniesStarted++;
            MakeDMap(ColonyUpdateFlag = 1);
            DrawMap();
            EditMessage(WindPromptStrs[PROMPT_COLONY_STARTED], 120L, 1);
            if (QueenStorageB <= 0) {
                RestartSimulation();
                return;
            }
            UpdateYard();
        } else {
            EditMessage(WindPromptStrs[PROMPT_OUT_OF_BOUNDS], 120L, 1);
            myBeginSound(SND_REJECT, 0, 0x7e);
            if (GetAsyncKeyState(0x10) & 0x8000)
                myDelay(30L);
        }
    } while (GetAsyncKeyState(0x10) & 0x8000);
    RestartSimulation();
    return;
out:
    EditMessage(0L, -2L, 1);
    RestartSimulation();
}

extern int far RRand(int limit);
extern void far AddFood(int count, int sound);
extern void far myBeginSoundReverse(int a, int b, int c);
extern void far myBeginSoundList(int a);
extern void far MakeNewHoleR(int x);
extern void far MakeNewHoleB(int x);
extern int far AlwaysHealthy;
extern int near HealthB;
extern int far Invincible;
extern int far RevSpider;
extern int far MeSMode;

/*
 * Take one R RRand(15) choice and apply its ant, food, hole, health, cheat or spider-mode
 * effect. Selected generators and redraws may consume additional random values.
 */
void far MysteryButton(void)
{
    int i;

    switch (RRand(15)) {
    case 0:
    case 1:
        AddSomeAnts(0);
        AddSomeAnts(0);
        break;
    case 2:
        AddSomeAnts(1);
        AddSomeAnts(1);
        break;
    case 3:
        KillSomeAnts(0);
        KillSomeAnts(0);
        break;
    case 4:
        KillSomeAnts(1);
        KillSomeAnts(1);
        break;
    case 5:
        AddFood(0x96, 1);
        break;
    case 6:
        myBeginSoundReverse(0x20, 0, 0x7e);
        SubtractFood();
        break;
    case 7:
        myBeginSoundList(0);
        break;
    case 8:
        for (i = 0; i < 0x20; i++)
            MakeNewHoleR(i * 2);
        break;
    case 9:
        for (i = 0; i < 0x20; i++)
            MakeNewHoleB(i * 2);
        break;
    case 10:
        AlwaysHealthy = 0;
        HealthB = 0;
        HealthR = 0;
        break;
    case 11:
        if (Invincible = !Invincible)
            myBeginSound(SND_ACCEPT, 0, 0x7e);
        else
            myBeginSound(SND_REJECT, 0, 0x7e);
        break;
    case 12:
        RevSpider = !RevSpider;
        break;
    case 13:
        PictStrnDialog(PIC_NONE, STR_GLEN_CAMPBELL_RIDDLE, 0);
        myBeginSoundList(1);
        PictStrnDialog(PIC_NONE, STR_ELVIS_MINUS_TWO, 0);
        break;
    case 14:
        MeSMode = 8;
        myBeginSound(SND_ACCEPT, 0x2b77, 0x7e);
        break;
    }
}

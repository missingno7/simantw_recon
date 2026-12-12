/* ANTEDIT_MODULE. Detailed view, tile caches, spider and message balloons. */

#define MAP_PLANE_YARD 0
#define MAP_PLANE_SURFACE 1
#define MAP_PLANE_BLACK_NEST 2
#define MAP_PLANE_RED_NEST 3
#define GAME_RUNNING 0
#define EDIT_SCENT_NONE -1
#define BALLOON_BLACK_FIGHT 0
#define BALLOON_RED_FIGHT 1
#define BALLOON_EGG_QUEEN_REST 2
#define BALLOON_SPIDER_PIXELS 10
#define TILESET_YARD 0x3e8
#define TILESET_HOUSE 0x3e9
#define WIN_EDIT 0x0

typedef unsigned Handle;
typedef unsigned char far *Bits;
struct Rect { int left, top, right, bottom; };
typedef struct MapPoint { int x, y; } Pnt;
struct EditEvent { char reserved[12]; int code; };
struct Bitmap {
    unsigned type;
    unsigned char flags, reserved[5];
    unsigned width, height;
};

extern int near editWidth, near editHeight;
int near tileWidth = 16;
int near tileHeight = 16;
static unsigned char far * near groundCache = 0;
static unsigned far * near lifeCache = 0;
char far * near editMessage = 0;
long near editMessageRemoveTime = 0;
int near editForce = 1;
Handle near editBuf = 0;
Bits near theEditBufPtr = 0;
int near scrollBarFlag = 0;

static int far penX = 0;
static Handle far groundHandle = 0;
static Handle far lifeHandle = 0;
int far editBufInvalidFlag = 0;
static struct Rect near balTileRect;
static int near penY;

extern unsigned char near displayType;
extern int near win_hwnd[];
extern int near updateRgn;
extern int near MapPlane;
extern Pnt far MapPnt;
extern struct Rect far editTileRect;
extern int far TERRAINset;
extern int far Barrier;
extern Handle far terrainTiles, tileBufNest, tileBufOver;
extern int far tileDsp;
extern int near ELayerMode;
extern int far GamePaused, OptionStates[];
extern int far MapMode, TutLesson, LessonTemp;
extern int near _foreColor, near _backColor;
extern int near MeHealth, near HealthB, near HealthR;
extern int far MeWarnHealth, BlkWarnHealth;
extern unsigned near lifeTile;
extern unsigned char near grndTile;

extern int far TileIsVisible(int plane, int x, int y);
extern void far DoCalcTile(int x, int y);
extern void far myServiceSong(void);
extern void far WinPrintf(char far *, ...);
extern Handle far db_LoadObject(int id, int kind, int lock);
extern void far db_UnhookObject(int id, int kind);
extern void far db_PurgeObject(int id, int kind);
extern void far db_ReleaseHandle(Handle h);
extern void far mem_Free(Handle h);
extern unsigned long far mem_Size(Handle h);
extern Handle far mem_Alloc(unsigned long bytes, int kind, char far *name);
extern void far * far mem_Lock(Handle h);
extern int far mem_Unlock(Handle h);
extern void *memset(void *, int, unsigned);
extern void *memmove(void *, const void *, unsigned);
extern void *_fmemcpy(void *, const void *, unsigned);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern int abs(int);

extern void far ConvertMaskBitmap(Bits, Bits, Bits, int, int);
extern void far ConvertMaskBitmap2(Bits, Bits, int, int, int, int, int, int);
extern void far CopyMaskBitmap2(Bits, Bits, int, int, int, int, int, int);
extern void far CopyMonoMaskBitmap(Bits, Bits, int, int, int, int, int, int);
extern void far PlotLine(int, int, int, int, int, Bits, int, int, int);
extern void far PlotMonoLine(int, int, int, int, int, Bits, int, int, int);
extern void far GSetAttrib(int, int, int);
extern int far ConvColor(int);
extern void far GRectFill(struct Rect far *, int);
extern void far GRectOutline(struct Rect far *, int);
extern void far GRectInv(struct Rect far *);
extern void far win_SetColorFromObjNum(int);
extern void far win_GetObjRect(int, struct Rect far *);
extern void far win_SetObjFormatStr(int, char far *);
extern void far win_DrawTitle(int);
extern void far font_SetFont(int);
extern Handle far MakeBalloon(char far *, int);
extern void far DoFastBitmap(int, int, int, int, Bits, int);
extern void far DoFastMonoBitmap(int, int, int, int, Bits);
extern void far MSClipStart(int);
extern void far MSClipEnd(void);
extern void far EraseMapCursor(void);
extern void far DrawMapCursor(void);
extern int far win_IsWinInFront(int);
extern int far win_IsWinExposed(int);
extern long far TickCount(void);
extern int far CurGameType;
extern char far * far * far MiscStrs;
extern char far * far * far ScenarioNameStrs;

extern void far pascal InvalidateRect(int, struct Rect far *, int);
extern int far pascal RectInRegion(unsigned, struct Rect far *);
extern void far pascal GetScrollRange(int, int, int far *, int far *);
extern void far pascal SetScrollRange(int, int, int, int, int);
extern int far pascal GetScrollPos(int, int);
extern int far pascal SetScrollPos(int, int, int, int);

extern void far clip_SetWin(int window);
extern void far clip_Off(void);
extern void far clip_Push(void);
extern void far clip_Pop(void);
extern void far processEdit(struct EditEvent far *event);
extern void far DoWinHelp(int mode);
extern void far EditToolsMenu(void);
extern void far SetMapPlane(int plane);
extern void far GotoMyAnt(void);
extern void far GotoSpider(void);
extern void far GotoBQueen(void);
extern void far GotoRQueen(void);

extern void far SetPause(int pause);
extern void far EditScentMenu(void);
extern void far DoHealthSetY(struct EditEvent far *event, int mode);
extern void far DoWarnSetB(struct EditEvent far *event, int mode);
extern void far win_Open(int flags);
extern int far win_IsWinOpen(int window);

extern unsigned int far pascal CreateRectRgn(int left, int top, int right, int bottom);
extern void far pascal ScrollWindow(unsigned int window, int dx, int dy, struct Rect far *rect, struct Rect far *clip);
extern int far pascal GetUpdateRgn(unsigned int window, unsigned int region, int erase);
extern void far pascal ValidateRgn(unsigned int window, unsigned int region);
extern void far pascal UpdateWindow(unsigned int window);
extern void far pascal InvalidateRgn(unsigned int window, unsigned int region, int erase);
extern int far pascal DeleteObject(unsigned int object);

extern void far EditScrollLeftAsm(Bits, unsigned far *, int, int);
extern void far EditScrollLeftColor(Bits, Bits, unsigned far *, int, int, int, int);

extern void far EditScrollRightAsm(Bits, unsigned far *, int, int);
extern void far EditScrollRightColor(Bits, Bits, unsigned far *, int, int, int, int);

extern void far EditScrollUpAsm(Bits, unsigned far *, int, int);
extern void far EditScrollUpColor(Bits, Bits, unsigned far *, int, int, int, int);

extern void far EditScrollDownAsm(Bits, unsigned far *, int, int);
extern void far EditScrollDownColor(Bits, Bits, unsigned far *, int, int, int, int);

extern void far XferTileColor(Bits, int, int, int, int, int, int, int, Bits);
extern void far XferTileMono(Bits, int, int, int, int, int, int, int, Bits);
extern void far XferLifeTileColor(Bits, int, int, int, int, int, int, int, Bits);
extern void far XferLifeTileMono(Bits, int, int, int, int, int, int, int, Bits);

extern int far SpidOn;
extern int near SpidX, near SpidY, near SpidDir;
extern int far spiderTileLeft, spiderTileTop;
extern struct Rect far spiderRect;
extern Pnt far spiderBuf;
extern int far LastSMode;
extern int far SMode, Scycle, MeSMode, MeMode;
extern signed char far DBodX[], DBodY[], BodX[], BodY[];
extern signed char far Dy8[8], Dx8[8];
extern long far SpidBalloonTicks;
extern int far WantSpiderBalloon, SpidMsgOffset;
extern char far * far * far SpiderMsgs;
extern int far SRand64(void);
extern int far SRand32(void);
extern int far SRand4(void);
extern int far SRand2(void);
extern int far SRand1(unsigned);
extern int far CurBalloonCnt;
extern Pnt far CurBalloonPnts[6];
extern int far CurBalloonPlane[6], CurBalloonFlags[6];
extern char far * far CurBalloonMsgs[6];

extern signed char far PyT[4];
extern signed char far PxT[4];
extern signed char far PyT2[4];
extern signed char far PxT2[4];
extern signed char far PyD[4];
extern signed char far PxD[4];
extern signed char far PyD2[4];
extern signed char far PxD2[4];
extern signed char far Ly[4];
extern signed char far Lx[4];
extern signed char far L1yA[8];
extern signed char far L1xA[8];
extern signed char far L1yB[8];
extern signed char far L1xB[8];
extern signed char far L2yA[8];
extern signed char far L2xA[8];
extern signed char far L2yB[8];
extern signed char far L2xB[8];
extern signed char far L3yA[8];
extern signed char far L3xA[8];
extern signed char far L3yB[8];
extern signed char far L3xB[8];
extern signed char far L4yA[8];
extern signed char far L4xA[8];
extern signed char far L4yB[8];
extern signed char far L4xB[8];
extern signed char far Dy[4];
extern signed char far Dx[4];
extern signed char far D1yA[8];
extern signed char far D1xA[8];
extern signed char far D1yB[8];
extern signed char far D1xB[8];
extern signed char far D2yA[8];
extern signed char far D2xA[8];
extern signed char far D2yB[8];
extern signed char far D2xB[8];
extern signed char far D3yA[8];
extern signed char far D3xA[8];
extern signed char far D3yB[8];
extern signed char far D3xB[8];
extern signed char far D4yA[8];
extern signed char far D4xA[8];
extern signed char far D4yB[8];
extern signed char far D4xB[8];

extern int far EggBalloonCnt;
extern Pnt far CurEggPnt;
extern int far CurEggPlane;
extern Pnt far LastEggPnt;
extern int far LastEggPlane;
extern int far FightBalloonCnt;
extern Pnt far CurFightPnt;
extern int far CurFightPlane;
extern Pnt far LastFightPnt;
extern int far LastFightPlane;
extern int far QueenBalloonCnt;
extern Pnt far CurQueenPnt;
extern int far CurQueenPlane;
extern Pnt far LastQueenPnt;
extern int far LastQueenPlane;
extern int far RestBalloonCnt;
extern Pnt far CurRestPnt;
extern int far CurRestPlane;
extern Pnt far LastRestPnt;
extern int far LastRestPlane;
extern int far WantBFightBalloon;
extern int far BFightBalloonIndex;
extern char far * far * far BFightMsgs;
extern int far WantRFightBalloon;
extern int far RFightBalloonIndex;
extern char far * far * far RFightMsgs;
extern int far WantEggBalloon;
extern long far BFightBalloonTicks;
extern long far RFightBalloonTicks;
extern long far EggBalloonTicks;
extern long far QueenBalloonTicks;
extern int far EggBalloonIndex;
extern char far * far * far EggMsgs;
extern int far WantQueenBalloon;
extern int far QueenBalloonIndex;
extern char far * far * far QueenMsgs;
extern int far WantRestBalloon;
extern int far RestBalloonIndex;
extern char far * far * far RestMsgs;
extern long far RestBalloonTicks;

static int near ScrollEditBy(int dx, int dy);
static void near RedrawTile(int x, int y);
static void near PutLifeAndTile(int x, int y);
static int near UpdateEditBuffers(void);
void far UpdateEdit(void);
void far BoundEditPosition(void);
void far ResetEditScrollRange(void);
void far DrawEditGraphs(void);
void far InvalidUpdateEdit(void);
void far PreDrawSpider(void);
void far DrawSpider(void);
void far DrawLegs(int x, int y, int dir, int frame);
void far DrawPalps(int x, int y, int dir);
void far AddMsgBalloon(int x, int y, int plane, int style, char far *msg);
void far PreDrawBalloons(void);
void far DrawBalloons(void);

void far ZapEuMapAt(int plane, int x, int y)
{
    int h;
    int v;

    if (TileIsVisible(plane, x, y) == 1) {
        h = x;
        if (h >= 0 && h < editWidth) {
            v = y;
            if (v >= 0 && v < editHeight)
                lifeCache[v * editWidth + h] = -1;
        }
    }
}

void far InvalEuMap(int left, int top, int right, int bottom)
{
    int x;
    int i;
    int y;

    if (left < 0)
        left = 0;
    else if (right > 127)
        right = 127;
    if (top < 0)
        top = 0;
    else if (bottom > 63)
        bottom = 63;
    for (y = top; y <= bottom; y++) {
        i = y * editWidth + left;
        for (x = left; x <= right; x++, i++)
            if (x >= 0 && x < editWidth && y >= 0 && y < editHeight)
                lifeCache[i] = -1;
    }
}

static void near LoadTerrainTiles(int set)
{
    static int far terrainSetState = -1;

    if (terrainSetState != set) {
        terrainSetState = set;
        TERRAINset = set;
        if (terrainTiles)
            mem_Free(terrainTiles);
        terrainTiles = db_LoadObject(10 - set, 9, 1);
        db_UnhookObject(10 - set, 9);
    }
}

void far OverlayTileSet(int type, int id)
{
    if (type == 0) {
        if (id == TILESET_HOUSE) {
            LoadTerrainTiles(1);
            Barrier = 0x90;
        } else if (id == TILESET_YARD) {
            LoadTerrainTiles(0);
            Barrier = 0x50;
        }
    }
}

void far LoadTiles(void)
{
    int i;
    unsigned n;
    unsigned long offset;
    Handle h;
    Bits p, nest, over;

    tileBufOver = 0;
    tileBufNest = 0;
    terrainTiles = 0;
    LoadTerrainTiles(0);
    if (!(displayType & 1)) {
        tileDsp = 1;
        if (displayType == 10) {
            tileBufNest = mem_Alloc(0xf009UL, 1, "tilebufnest");
            nest = mem_Lock(tileBufNest);
            h = db_LoadObject(18, 9, 1);
            offset = mem_Size(h);
            p = mem_Lock(h);
            _fmemcpy((Bits)((long)nest + 0x0L), p, (unsigned)offset);
            mem_Unlock(h);
            db_PurgeObject(18, 9);
            h = db_LoadObject(19, 9, 1);
            offset = mem_Size(h);
            p = mem_Lock(h);
            _fmemcpy((Bits)((long)nest + 0x4000L), p, (unsigned)offset);
            mem_Unlock(h);
            db_PurgeObject(19, 9);
            h = db_LoadObject(20, 9, 1);
            offset = mem_Size(h);
            p = mem_Lock(h);
            _fmemcpy((Bits)((long)nest + 0x8000L), p, (unsigned)offset);
            mem_Unlock(h);
            db_PurgeObject(20, 9);
            mem_Unlock(tileBufNest);
            tileBufOver = mem_Alloc(0xf009UL, 1, "tilebufover");
            over = mem_Lock(tileBufOver);
            h = db_LoadObject(15, 9, 1);
            offset = mem_Size(h);
            p = mem_Lock(h);
            _fmemcpy((Bits)((long)over + 0x0L), p, (unsigned)offset);
            mem_Unlock(h);
            db_PurgeObject(15, 9);
            h = db_LoadObject(16, 9, 1);
            offset = mem_Size(h);
            p = mem_Lock(h);
            _fmemcpy((Bits)((long)over + 0x4000L), p, (unsigned)offset);
            mem_Unlock(h);
            db_PurgeObject(16, 9);
            h = db_LoadObject(17, 9, 1);
            offset = mem_Size(h);
            p = mem_Lock(h);
            _fmemcpy((Bits)((long)over + 0x8000L), p, (unsigned)offset);
            mem_Unlock(h);
            db_PurgeObject(17, 9);
            mem_Unlock(tileBufOver);
        } else {
            tileBufNest = mem_Alloc(0xf009UL, 1, "tilebufnest");
            nest = mem_Lock(tileBufNest);
            h = db_LoadObject(18, 9, 1);
            offset = mem_Size(h);
            p = mem_Lock(h);
            for (i = 0, offset = 0; i < 128; i++, offset += 160)
                ConvertMaskBitmap((Bits)((long)nest + (long)offset + 0x0L),
                                  (Bits)((long)nest + (long)offset + 0x80L),
                                  (Bits)((long)p + (long)offset), 16, 16);
            mem_Unlock(h);
            db_PurgeObject(18, 9);
            h = db_LoadObject(19, 9, 1);
            offset = mem_Size(h);
            p = mem_Lock(h);
            for (i = 0, offset = 0; i < 128; i++, offset += 160)
                ConvertMaskBitmap((Bits)((long)nest + (long)offset + 0x5000L),
                                  (Bits)((long)nest + (long)offset + 0x5080L),
                                  (Bits)((long)p + (long)offset), 16, 16);
            mem_Unlock(h);
            db_PurgeObject(19, 9);
            h = db_LoadObject(20, 9, 1);
            offset = mem_Size(h);
            p = mem_Lock(h);
            for (i = 0, offset = 0; i < 128; i++, offset += 160)
                ConvertMaskBitmap((Bits)((long)nest + (long)offset + 0xa000L),
                                  (Bits)((long)nest + (long)offset + 0xa080L),
                                  (Bits)((long)p + (long)offset), 16, 16);
            mem_Unlock(h);
            db_PurgeObject(20, 9);
            mem_Unlock(tileBufNest);
            tileBufOver = mem_Alloc(0xf009UL, 1, "tilebufover");
            over = mem_Lock(tileBufOver);
            h = db_LoadObject(15, 9, 1);
            offset = mem_Size(h);
            p = mem_Lock(h);
            for (i = 0, offset = 0; i < 128; i++, offset += 160)
                ConvertMaskBitmap((Bits)((long)over + (long)offset + 0x0L),
                                  (Bits)((long)over + (long)offset + 0x80L),
                                  (Bits)((long)p + (long)offset), 16, 16);
            mem_Unlock(h);
            db_PurgeObject(15, 9);
            h = db_LoadObject(16, 9, 1);
            offset = mem_Size(h);
            p = mem_Lock(h);
            for (i = 0, offset = 0; i < 128; i++, offset += 160)
                ConvertMaskBitmap((Bits)((long)over + (long)offset + 0x5000L),
                                  (Bits)((long)over + (long)offset + 0x5080L),
                                  (Bits)((long)p + (long)offset), 16, 16);
            mem_Unlock(h);
            db_PurgeObject(16, 9);
            h = db_LoadObject(17, 9, 1);
            offset = mem_Size(h);
            p = mem_Lock(h);
            for (i = 0, offset = 0; i < 128; i++, offset += 160)
                ConvertMaskBitmap((Bits)((long)over + (long)offset + 0xa000L),
                                  (Bits)((long)over + (long)offset + 0xa080L),
                                  (Bits)((long)p + (long)offset), 16, 16);
            mem_Unlock(h);
            db_PurgeObject(17, 9);
            mem_Unlock(tileBufOver);
        }
    } else {
        tileDsp = 3;
        h = db_LoadObject(13, 9, 1);
        tileBufNest = mem_Alloc(mem_Size(h), 1, "tilebufnest");
        nest = mem_Lock(tileBufNest);
        p = mem_Lock(h);
        n = mem_Size(h);
        _fmemcpy(nest, p, (unsigned)n);
        mem_Unlock(h);
        mem_Unlock(tileBufNest);
        db_PurgeObject(13, 9);
        h = db_LoadObject(14, 9, 1);
        tileBufOver = mem_Alloc(mem_Size(h), 1, "tilebufover");
        over = mem_Lock(tileBufOver);
        p = mem_Lock(h);
        i = mem_Size(h);
        _fmemcpy(over, p, (unsigned)i);
        mem_Unlock(h);
        mem_Unlock(tileBufOver);
        db_PurgeObject(14, 9);
    }
}

void far ClearEditDeltaTables(void)
{
  if (groundHandle)
  {
    mem_Unlock(groundHandle);
    mem_Free(groundHandle);
    groundHandle = 0;
  }
  if (lifeHandle)
  {
    mem_Unlock(lifeHandle);
    mem_Free(lifeHandle);
    lifeHandle = 0;
  }
  groundCache = mem_Lock(groundHandle = mem_Alloc(((long)editHeight) * editWidth, 1, "editdisptile"));
  lifeCache = mem_Lock(lifeHandle = mem_Alloc(((long)editHeight) * editWidth * 2, 1, "editdisplife"));
  memset(lifeCache, -1, editHeight * editWidth * 2);
  editBufInvalidFlag = 0;
}

void far ProcEditEvent(struct EditEvent far *event)
{
    clip_SetWin(WIN_EDIT);
    switch (event->code) {
    case 4:
    case 21:
        processEdit(event);
        break;
    case 6:
        DoWinHelp(2);
        break;
    case 7:
        EditToolsMenu();
        break;
    case 8:
        SetMapPlane(MAP_PLANE_SURFACE);
        break;
    case 9:
        SetMapPlane(MAP_PLANE_BLACK_NEST);
        break;
    case 10:
        SetMapPlane(MAP_PLANE_RED_NEST);
        break;
    case 11:
        GotoMyAnt();
        break;
    case 12:
        GotoSpider();
        break;
    case 13:
        GotoBQueen();
        break;
    case 14:
        GotoRQueen();
        break;
    case 15:
        SetPause(GamePaused == GAME_RUNNING);
        break;
    case 16:
        EditScentMenu();
        break;
    case 17:
        DoHealthSetY(event, 17);
        break;
    case 18:
        DoWarnSetB(event, 18);
        break;
    }
    clip_Off();
}

static void near ResizeEdit(void)
{
    int h, w;

    win_GetObjRect(4, &editTileRect);

    h = (editTileRect.bottom - editTileRect.top + tileHeight - 1) / tileHeight;
    editHeight = h;
    w = (editTileRect.right - editTileRect.left + tileWidth - 1) / tileWidth;
    editWidth = w;
    editTileRect.right = editTileRect.left + w * tileWidth;
    editTileRect.bottom = editTileRect.top + h * tileHeight;

    ClearEditDeltaTables();
    BoundEditPosition();
    ResetEditScrollRange();
}

void far win_EditChanged(void)
{
    ResizeEdit();
}

void far OpenEditWindow(void)
{
    win_Open(WIN_EDIT);
}

void MakeEditOpen(void)
{
    if (!win_IsWinOpen(0)) win_Open(0);
}

void far ForceUpdateEdit(void)
{
    UpdateEdit();
}

void far DoEditUpdateDraw(void)
{
    ForceUpdateEdit();
}

static char near tileError[] = "PutLifeAndTile: something went wrong\n";

void far ScrollEditArrays(int dx, int dy)
{
    int y;

    if (dy > 0) {
        memmove(lifeCache + dy * editWidth + dx, lifeCache, ((editHeight - dy) * editWidth - dx) * 2);
        memmove(groundCache + dy * editWidth + dx, groundCache, (editHeight - dy) * editWidth - dx);
        memset(lifeCache, -1, dy * editWidth * 2);
        memset(groundCache, -1, dy * editWidth);
    } else if (dy < 0) {
        dy = -dy;
        memmove(lifeCache, lifeCache + (dy * editWidth - dx), ((editHeight - dy) * editWidth + dx) * 2);
        memmove(groundCache, groundCache + (dy * editWidth - dx), (editHeight - dy) * editWidth + dx);
        memset(lifeCache + (editHeight - dy - 1) * editWidth, -1, (dy + 1) * editWidth * 2);
        memset(groundCache + (editHeight - dy - 1) * editWidth, -1, (dy + 1) * editWidth);
    } else if (dx) {
        if (dx < 0) {
            dx = -dx;
            memmove(lifeCache, lifeCache + dx, (editHeight * editWidth - dx) * 2);
            memmove(groundCache, groundCache + dx, editHeight * editWidth - dx);
            dx = -dx;
        } else {
            memmove(lifeCache + dx, lifeCache, (editHeight * editWidth - dx) * 2);
            memmove(groundCache + dx, groundCache, editHeight * editWidth - dx);
        }
    }
    if (dx) {
        if (dx < 0) {
            dx = -dx;
            for (y = 0; y < editHeight; y++) {
                memset(lifeCache + y * editWidth + (editWidth - dx - 1), -1, (dx + 1) * 2);
                memset(groundCache + y * editWidth + (editWidth - dx - 1), -1, dx + 1);
            }
        } else {
            for (y = 0; y < editHeight; y++) {
                memset(lifeCache + y * editWidth, -1, dx * 2);
                memset(groundCache + y * editWidth, -1, dx);
            }
        }
    }
}

void far ScrollEditWindow(int nx, int ny)
{
    struct Rect rect;
    unsigned int region;

    region = CreateRectRgn(0, 0, 1, 1);
    rect.left = editTileRect.left;
    rect.top = editTileRect.top;
    rect.right = rect.left + tileWidth * editWidth;
    rect.bottom = rect.top + tileHeight * editHeight;
    ScrollWindow(win_hwnd[0], tileWidth * (nx - MapPnt.x), tileHeight * (ny - MapPnt.y), &rect, &rect);
    GetUpdateRgn(win_hwnd[0], region, 0);
    ValidateRgn(win_hwnd[0], region);
    UpdateWindow(win_hwnd[0]);
    InvalidateRgn(win_hwnd[0], region, 0);
    DeleteObject(region);
}

static int near ScrollEditBy(int dx, int dy)
{
    unsigned long error;
    int i;
    unsigned long fraction;
    int yStep;
    int xStep;
    int xDistance;
    int yDistance;

    if (dx == 0) {
        if (dy == 0)
            return 0;
    }
    xDistance = dx;
    xStep = 1;
    yStep = 1;
    yDistance = dy;
    error = 0;
    if (xDistance < 0) {
        xDistance = -xDistance;
        xStep = -1;
    }
    if (yDistance < 0) {
        yDistance = -yDistance;
        yStep = -1;
    }
    if (yDistance >= xDistance) {
        fraction = ((unsigned long)xDistance << 16) / yDistance;
        for (i = 0; i < yDistance; i++) {
            MapPnt.y += yStep;
            error += fraction;
            if ((error >> 16) & 1) {
                MapPnt.x += xStep;
                error ^= 0x10000L;
            }
        }
    } else {
        fraction = ((unsigned long)yDistance << 16) / xDistance;
        for (i = 0; i < xDistance; i++) {
            MapPnt.x += xStep;
            error += fraction;
            if ((error >> 16) & 1) {
                MapPnt.y += yStep;
                error ^= 0x10000L;
            }
        }
    }
    return 1;
}

static void near CalculateEditTile(int x, int y)
{
    int ax = x + MapPnt.x;
    int ay = y + MapPnt.y;
    if (ay > 63) {
        ax += 64;
        ay &= 63;
    }
    DoCalcTile(ax, ay);
}

static void near RedrawTile(int x, int y)
{
    int i, ay;
    struct Rect r;

    /* The original checks map coordinates here, then calculates them again
       in the tile lookup. The DOS version reported an out-of-range row. */
    i = MapPnt.x + x;
    ay = MapPnt.y + y;
    if (ay > 63) {
        i += 64;
        ay &= 63;
    }
    CalculateEditTile(x, y);
    i = y * editWidth + x;
    if (lifeCache[i] == -2) {
        lifeCache[i]++;
        return;
    }
    if (lifeCache[i] != lifeTile || groundCache[i] != grndTile || editForce) {
        if (lifeTile)
            PutLifeAndTile(x, y);
        else {
            Bits buf = theEditBufPtr;
            Bits tiles = mem_Lock(terrainTiles);
            if (!(displayType & 1))
                XferTileColor(buf, x, y, tileHeight, tileWidth, editHeight, editWidth, grndTile, tiles);
            else
                XferTileMono(buf, x, y, tileHeight, tileWidth, editHeight, editWidth, grndTile, tiles);
            mem_Unlock(terrainTiles);
        }
        lifeCache[i] = lifeTile;
        groundCache[i] = grndTile;

        r.left = x * tileWidth + editTileRect.left;
        r.top = y * tileHeight + editTileRect.top;
        r.right = r.left + tileWidth;
        r.bottom = r.top + tileHeight;
        InvalidateRect(win_hwnd[0], &r, 0);
    }
}

static void near PutLifeAndTile(int x, int y)
{
    Bits buf = theEditBufPtr;
    int nest;
    Bits life, ground, groundBits, lifeBits;
    char far *mask;
    long stride;
    int i, j;

    if (lifeTile >= 0x380) {
        lifeTile -= 0x280;
        nest = 0;
    } else if (lifeTile >= 0x300) {
        lifeTile -= 0x200;
        nest = 1;
    } else if (lifeTile >= 0x200) {
        lifeTile -= 0x200;
        nest = 1;
    } else {
        lifeTile -= 0x100;
        nest = 0;
    }
    if (nest == 1)
        life = mem_Lock(tileBufNest);
    else
        life = mem_Lock(tileBufOver);
    ground = mem_Lock(terrainTiles);
    if (!(displayType & 1)) {
        if (displayType == 10) {
            XferTileColor(buf, x, y, tileHeight, tileWidth, editHeight, editWidth, grndTile, ground);
            XferLifeTileColor(buf, x, y, tileHeight, tileWidth, editHeight, editWidth, lifeTile, life);
        } else {
            groundBits = (Bits)((long)ground + grndTile * 128L);
            x = x * tileWidth >> 1;
            y = (editHeight - y) * tileHeight - 1;
            stride = ((long)tileWidth * editWidth * 4 + 31) / 32 * 4;
            lifeBits = (Bits)((long)life + lifeTile * 160UL);
            mask = (char far *)((long)life + lifeTile * 160UL + 128L);
            for (i = 0; i < tileHeight; i++, y--) {
                for (j = 0; j < (tileWidth >> 1); j++) {
                    switch ((mask[i * 2 + (j >> 2)] << ((j & 3) * 2)) & 0xc0) {
                    case 0:
                        (buf + y * (int)stride)[x + j] = groundBits[(tileHeight - i - 1) * (tileWidth / 2) + j];
                        break;
                    case 0x40:
                        (buf + y * (int)stride)[x + j] =
                            (groundBits[(tileHeight - i - 1) * (tileWidth / 2) + j] & 0xf0) |
                            (lifeBits[(tileHeight - i - 1) * (tileWidth / 2) + j] & 0x0f);
                        break;
                    case 0x80:
                        (buf + y * (int)stride)[x + j] =
                            (lifeBits[(tileHeight - i - 1) * (tileWidth / 2) + j] & 0xf0) |
                            (groundBits[(tileHeight - i - 1) * (tileWidth / 2) + j] & 0x0f);
                        break;
                    case 0xc0:
                        (buf + y * (int)stride)[x + j] = lifeBits[(tileHeight - i - 1) * (tileWidth / 2) + j];
                        break;
                    default:
                        WinPrintf(tileError);
                    }
                }
            }
        }
    } else {
        XferTileMono(buf, x, y, tileHeight, tileWidth, editHeight, editWidth, grndTile, ground);
        XferLifeTileMono(buf, x, y, tileHeight, tileWidth, editHeight, editWidth, lifeTile, life);
    }
    mem_Unlock(terrainTiles);
    if (nest == 1)
        mem_Unlock(tileBufNest);
    else
        mem_Unlock(tileBufOver);
}

void far UpdateEdit(void)
{
    static int near lastMapX = -1, near lastMapY = -1, near lastMapPlane = -1, near lastTerrain = -1;

    if (!win_IsWinOpen(WIN_EDIT))
        return;
    if (scrollBarFlag)
        ScrollEditWindow(lastMapX, lastMapY);
    else if (lastMapX != -1 && lastMapY != -1 &&
             (lastMapX != MapPnt.x || lastMapY != MapPnt.y) &&
             MapPnt.x - editWidth < lastMapX && MapPnt.x + editWidth > lastMapX &&
             MapPnt.y - editHeight < lastMapY && MapPnt.y + editHeight > lastMapY &&
             MapPlane == lastMapPlane && TERRAINset == lastTerrain &&
             win_IsWinInFront(WIN_EDIT) && win_IsWinExposed(WIN_EDIT)) {
        ScrollEditWindow(lastMapX, lastMapY);
        editBufInvalidFlag = 1;
        ScrollEditArrays(lastMapX - MapPnt.x, lastMapY - MapPnt.y);
    }
    if (TERRAINset != lastTerrain)
        editForce = 1;
    lastMapX = MapPnt.x;
    lastMapY = MapPnt.y;
    lastMapPlane = MapPlane;
    lastTerrain = TERRAINset;
    UpdateEditBuffers();
    editForce = 0;
    UpdateWindow(win_hwnd[0]);
    ResetEditScrollRange();
    MSClipStart(win_hwnd[0]);
    DrawEditGraphs();
    MSClipEnd();
}

void far UpdateEditWindow(void)
{
    UpdateEdit();
}

void far UpdateEditIfBufInvalid(void)
{
    int region;

    if (!editBufInvalidFlag)
        return;

    region = CreateRectRgn(0, 0, 10, 10);
    GetUpdateRgn(win_hwnd[0], region, 0);
    ValidateRgn(win_hwnd[0], region);
    UpdateWindow(win_hwnd[0]);
    DeleteObject(region);
    editForce = 1;
    UpdateEditBuffers();
    editForce = 0;
}

void far DrawEdit(void)
{
}

void far win_DrawEditWindow(int flags)
{
    struct Rect rect;
    Bits buf;
    struct MapPoint drawOrigin;

    if (!(flags & 2))
        return;

    if (editBuf != 0) {
        if (updateRgn != 0 &&
            RectInRegion(updateRgn, (struct Rect far *)&editTileRect) == 0)
            goto skipBitmap;
        buf = mem_Lock(editBuf);
        drawOrigin.x = ((struct MapPoint far *)&editTileRect)->x;
        drawOrigin.y = ((struct MapPoint far *)&editTileRect)->y;
        if ((displayType & 1) == 0)
            DoFastBitmap(drawOrigin.x, drawOrigin.y, tileWidth * editWidth, tileHeight * editHeight, buf, 0);
        else
            DoFastMonoBitmap(drawOrigin.x, drawOrigin.y, tileWidth * editWidth, tileHeight * editHeight, buf);
        mem_Unlock(editBuf);
    }

skipBitmap:
    DrawEditGraphs();
    win_GetObjRect(7, &rect);
}

void far BoundEditPosition(void)
{
    int limit;
    int ylimit;

    ylimit = 0x40;
    switch (MapPlane) {
    case MAP_PLANE_YARD:
    case MAP_PLANE_SURFACE:
        limit = 0x80;
        break;
    default:
        limit = 0x40;
    }
    if (MapPnt.x < 0)
        MapPnt.x = 0;
    else if (MapPnt.x + editWidth > limit)
        MapPnt.x = limit - editWidth;
    if (MapPnt.y < 0)
        MapPnt.y = 0;
    else if (MapPnt.y + editHeight > ylimit)
        MapPnt.y = ylimit - editHeight;
}

static int near ScrollToCenter(int x, int y)
{
    int (near *scroll)(int, int) = ScrollEditBy;

    return scroll(x - MapPnt.x - editWidth / 2, y - MapPnt.y - editHeight / 2);
}

int far CenterEdit(int x, int y)
{
    int result;

    if (ScrollToCenter(x, y)) {
        BoundEditPosition();
        result = 1;
    } else
        result = 0;
    return result;
}

static int near UpdateEditBuffers(void)
{
    register int x;
    register int y;

    if (editBuf == 0) {
        ResizeEdit();
        editBuf = mem_Alloc((long)editHeight * tileHeight *
                            ((((long)tileWidth * editWidth * 4L + 31L) & ~0x18UL) >> 3) + 0x20L,
                            1, "editbuf");
    }
    theEditBufPtr = mem_Lock(editBuf);
    PreDrawSpider();
    PreDrawBalloons();
    for (y = 0; y < editHeight; ++y) {
        for (x = 0; x < editWidth; ++x)
            RedrawTile(x, y);
        myServiceSong();
    }
    if (editForce != 0)
        editBufInvalidFlag = 0;
    if (spiderTileLeft != 500) {
        DrawSpider();
        myServiceSong();
    }
    DrawBalloons();
    myServiceSong();
    mem_Unlock(editBuf);
    theEditBufPtr = 0;
    return 0;
}

void far DrawEditGraphs(void)
{
    static int far objs[3] = { 0x11, 0x12, 0x13 };
    int obj;
    int h;
    long frac;
    struct Rect r;
    static int far * far vals[3] = { &MeHealth, &HealthB, &HealthR };
    int i;
    int top;

    if (displayType == 10 || displayType == 9)
        return;
    for (i = 0; i < 3; i++) {
        obj = objs[i];
        frac = ((long)*vals[i] << 16) / 100;
        win_SetColorFromObjNum(obj);
        win_GetObjRect(obj, &r);
        h = r.bottom - r.top;
        top = r.top;
        r.top = r.bottom - (int)(h * frac / 0x10000L);
        if (r.top < r.bottom) {
            GRectFill(&r, _foreColor);
            if ((displayType & 1) && i == 0) {
                GSetAttrib(0, 0, 0);
                GRectOutline(&r, 1);
                win_SetColorFromObjNum(obj);
            }
        }
        if (r.top > top) {
            r.bottom = r.top; r.top = top;
            GRectFill(&r, _backColor);
        }
        if (i == 0) {
            r.top = (100 - MeWarnHealth) * h / 100 + top;
            r.bottom = r.top + 1;
            GRectFill(&r, ConvColor(15));
        }
        if (i == 1) {
            r.top = (100 - BlkWarnHealth) * h / 100 + top;
            r.bottom = r.top + 1;
            GRectInv(&r);
        }
    }
}

void far SetEditWinTitle(char far *text)
{
    if (text != 0) {
        win_SetObjFormatStr(1, text);
    } else {
        char buf[80];

        strcpy((char far *)buf, "SimAnt");
        strcat((char far *)buf, MiscStrs[15]);
        strcat((char far *)buf, ScenarioNameStrs[CurGameType]);
        win_SetObjFormatStr(1, (char far *)buf);
    }

    if (win_IsWinOpen(0)) {
        clip_Push();
        clip_SetWin(0);
        win_DrawTitle(1);
        clip_Pop();
    }
}

void InvalidUpdateEdit(void)
{
    if (editBufInvalidFlag && !scrollBarFlag) {
        editForce = 1;
        InvalidateRect(win_hwnd[0], (void far *)0, 0);
    }
}

void far PreDrawSpider(void)
{
    int x, y, px, py;
    int sx, sy;

    spiderRect.top = 0x8000;
    spiderTileLeft = 500;
    spiderTileTop = 500;
    if (!SpidOn)
        return;
    y = MapPnt.y;
    x = MapPnt.x;
    px = x * tileWidth;
    py = y * tileHeight;
    sx = SpidX;
    sy = SpidY;
    if (displayType == 2) {
        sx = sx * 3 / 4;
        sy = sy * 3 / 4;
    }
    if (MapPlane != MAP_PLANE_SURFACE && MapPlane != MAP_PLANE_YARD)
        return;
    if (px > sx)
        return;
    if (editWidth * tileWidth + px < sx)
        return;
    if (py > sy)
        return;
    if (editHeight * tileHeight + py < sy)
        return;
    spiderBuf.x = 7 * tileWidth;
    spiderBuf.y = 7 * tileHeight;
    spiderTileLeft = SpidX / 16 - x - 3;
    spiderTileTop = SpidY / 16 - y - 3;
    InvalidUpdateEdit();
}

#define max(a,b) ((a) > (b) ? (a) : (b))
#define min(a,b) ((a) < (b) ? (a) : (b))

void far DrawSpider(void)
{
    int lx, ly, x, y;
    Handle h;
    struct Bitmap far *pic;
    Bits buf;
    struct Rect r;
    int i, j;

    if (SMode == 5) {
        lx = DBodX[Scycle];
        ly = DBodY[Scycle];
        h = db_LoadObject(Scycle + 1050, 2, 1);
    } else {
        lx = BodX[SpidDir];
        ly = BodY[SpidDir];
        h = db_LoadObject(SpidDir + 1000, 2, 1);
    }
    pic = mem_Lock(h);
    if (pic->type == 3) {
        buf = theEditBufPtr;
        x = lx - MapPnt.x * tileWidth + SpidX;
        y = ly - MapPnt.y * tileHeight + SpidY;
        if (!(displayType & 1)) {
            if (!(pic->flags & 0x80))
                ConvertMaskBitmap2(buf, (Bits)((long)pic + 12), tileHeight * editHeight,
                                 tileWidth * editWidth, pic->height, pic->width,
                                 x, tileHeight * editHeight - pic->height - y);
            else
                CopyMaskBitmap2(buf, (Bits)((long)pic + 12), tileHeight * editHeight,
                                 tileWidth * editWidth, pic->height, pic->width,
                                 x, tileHeight * editHeight - pic->height - y);
        } else
            CopyMonoMaskBitmap(buf, (Bits)((long)pic + 12), tileHeight * editHeight,
                             tileWidth * editWidth, pic->height, pic->width,
                             x, tileHeight * editHeight - pic->height - y);
        x -= lx;
        y -= ly;
        if (SMode != 5) {
            DrawLegs(x, y, SpidDir, Scycle & 7);
            DrawPalps(x, y, SpidDir);
        }
        if (spiderTileLeft >= 0) {
            r.left = spiderTileLeft * tileWidth + editTileRect.left;
            r.right = r.left + 7 * tileWidth;
        } else {
            r.left = editTileRect.left;
            r.right = r.left + (spiderTileLeft + 7) * tileWidth;
        }
        if (spiderTileTop >= 0) {
            r.top = spiderTileTop * tileHeight + editTileRect.top;
            r.bottom = r.top + 7 * tileHeight;
        } else {
            r.top = editTileRect.top;
            r.bottom = r.top + (spiderTileTop + 7) * tileHeight;
        }
        InvalidateRect(win_hwnd[0], &r, 0);
        i = spiderTileLeft;
        if (i < 0)
            i = 0;
        for (; i <= min(spiderTileLeft + 7, editWidth - 1); i++)
            for (j = max(spiderTileTop, 0); j <= min(spiderTileTop + 7, editHeight - 1); j++)
                lifeCache[j * editWidth + i] = -1;
    }
    mem_Unlock(h);
    db_ReleaseHandle(h);
    if (OptionStates[5]) {
        if (GamePaused == GAME_RUNNING && SpidBalloonTicks < TickCount()) {
            SpidBalloonTicks = TickCount() + SRand64() + 180;
            if (SRand2() == 0) {
                WantSpiderBalloon = 1;
                if (++SpidMsgOffset >= 5)
                    SpidMsgOffset = 0;
            } else
                WantSpiderBalloon = 0;
        }
        if (LastSMode == SMode && SMode <= 4) {
            if (WantSpiderBalloon)
                AddMsgBalloon((Dx8[SpidDir] << 3) + SpidX, (Dy8[SpidDir] << 3) + SpidY, 1, BALLOON_SPIDER_PIXELS,
                              SpiderMsgs[SMode * 5 + SpidMsgOffset]);
        } else {
            SpidBalloonTicks = TickCount() + SRand32() + 30;
            WantSpiderBalloon = 0;
            LastSMode = SMode;
        }
    }
}

void far ed_MoveTo(int x, int y)
{
    penX = x;
    penY = y;
}

void far ed_LineTo(int x, int y)
{
    Bits buf = theEditBufPtr;

    if (!(displayType & 1)) {
        if (abs(penX - x) > abs(penY - y)) {
            PlotLine(penX, penY, x, y, _foreColor, buf,
                         tileHeight * editHeight, tileWidth * editWidth,
                         (tileWidth * editWidth * 4 + 31) / 32 * 4);
            PlotLine(penX, penY + 1, x, y + 1, _foreColor, buf,
                         tileHeight * editHeight, tileWidth * editWidth,
                         (tileWidth * editWidth * 4 + 31) / 32 * 4);
        } else {
            PlotLine(penX, penY, x, y, _foreColor, buf,
                         tileHeight * editHeight, tileWidth * editWidth,
                         (tileWidth * editWidth * 4 + 31) / 32 * 4);
            PlotLine(penX + 1, penY, x + 1, y, _foreColor, buf,
                         tileHeight * editHeight, tileWidth * editWidth,
                         (tileWidth * editWidth * 4 + 31) / 32 * 4);
        }
    } else {
        if (abs(penX - x) > abs(penY - y)) {
            PlotMonoLine(penX, penY, x, y, _foreColor, buf,
                         tileHeight * editHeight, tileWidth * editWidth,
                         (tileWidth * editWidth + 31) / 32 * 4);
            PlotMonoLine(penX, penY + 1, x, y + 1, _foreColor, buf,
                         tileHeight * editHeight, tileWidth * editWidth,
                         (tileWidth * editWidth + 31) / 32 * 4);
        } else {
            PlotMonoLine(penX, penY, x, y, _foreColor, buf,
                         tileHeight * editHeight, tileWidth * editWidth,
                         (tileWidth * editWidth + 31) / 32 * 4);
            PlotMonoLine(penX + 1, penY, x + 1, y, _foreColor, buf,
                         tileHeight * editHeight, tileWidth * editWidth,
                         (tileWidth * editWidth + 31) / 32 * 4);
        }
    }
    penX = x;
    penY = y;
}

void far DrawPalps(int x, int y, int dir)
{
    int r;

    if (SMode <= 1 && MeSMode < 6)
        r = 0;
    else
        r = SRand1(4);
    if (MeMode == 1)
        GSetAttrib(ConvColor(1), 0, 0);
    else
        GSetAttrib(ConvColor(15), 0, 0);
    switch (dir) {
    case 0:
        ed_MoveTo(x + 4, y - 10);
        ed_LineTo(x + PxT[r], y + PyT[r]);
        ed_LineTo(x + PxT2[r], y + PyT2[r]);
        ed_MoveTo(x - 4, y - 10);
        ed_LineTo(x - PxT[r], y + PyT[r]);
        ed_LineTo(x - PxT2[r], y + PyT2[r]);
        break;
    case 1:
        ed_MoveTo(x + 10, y - 3);
        ed_LineTo(x + PxD[r], y + PyD[r]);
        ed_LineTo(x + PxD2[r], y + PyD2[r]);
        ed_MoveTo(x + 3, y - 10);
        ed_LineTo(x - PyD[r], y - PxD[r]);
        ed_LineTo(x - PyD2[r], y - PxD2[r]);
        break;
    case 2:
        ed_MoveTo(x + 10, y - 4);
        ed_LineTo(x - PyT[r], y - PxT[r]);
        ed_LineTo(x - PyT2[r], y - PxT2[r]);
        ed_MoveTo(x + 10, y + 4);
        ed_LineTo(x - PyT[r], y + PxT[r]);
        ed_LineTo(x - PyT2[r], y + PxT2[r]);
        break;
    case 3:
        ed_MoveTo(x + 10, y + 3);
        ed_LineTo(x + PxD[r], y - PyD[r]);
        ed_LineTo(x + PxD2[r], y - PyD2[r]);
        ed_MoveTo(x + 3, y + 10);
        ed_LineTo(x - PyD[r], y + PxD[r]);
        ed_LineTo(x - PyD2[r], y + PxD2[r]);
        break;
    case 4:
        ed_MoveTo(x + 4, y + 10);
        ed_LineTo(x + PxT[r], y - PyT[r]);
        ed_LineTo(x + PxT2[r], y - PyT2[r]);
        ed_MoveTo(x - 4, y + 10);
        ed_LineTo(x - PxT[r], y - PyT[r]);
        ed_LineTo(x - PxT2[r], y - PyT2[r]);
        break;
    case 5:
        ed_MoveTo(x - 10, y + 3);
        ed_LineTo(x - PxD[r], y - PyD[r]);
        ed_LineTo(x - PxD2[r], y - PyD2[r]);
        ed_MoveTo(x - 3, y + 10);
        ed_LineTo(x + PyD[r], y + PxD[r]);
        ed_LineTo(x + PyD2[r], y + PxD2[r]);
        break;
    case 6:
        ed_MoveTo(x - 10, y - 4);
        ed_LineTo(x + PyT[r], y - PxT[r]);
        ed_LineTo(x + PyT2[r], y - PxT2[r]);
        ed_MoveTo(x - 10, y + 4);
        ed_LineTo(x + PyT[r], y + PxT[r]);
        ed_LineTo(x + PyT2[r], y + PxT2[r]);
        break;
    case 7:
        ed_MoveTo(x - 10, y - 3);
        ed_LineTo(x - PxD[r], y + PyD[r]);
        ed_LineTo(x - PxD2[r], y + PyD2[r]);
        ed_MoveTo(x - 3, y - 10);
        ed_LineTo(x + PyD[r], y - PxD[r]);
        ed_LineTo(x + PyD2[r], y - PxD2[r]);
        break;
    }
}

void far DrawLegs(int x, int y, int dir, int frame)
{
    int other;

    other = (frame + 4) & 7;
    GSetAttrib(ConvColor(15), 0, 0);
    switch (dir) {
    case 0:
        ed_MoveTo(x + Lx[0], y + Ly[0]);
        ed_LineTo(x + L1xA[frame], y + L1yA[frame]);
        ed_LineTo(x + L1xB[frame], y + L1yB[frame]);
        ed_MoveTo(x + Lx[1], y + Ly[1]);
        ed_LineTo(x + L2xA[frame], y + L2yA[frame]);
        ed_LineTo(x + L2xB[frame], y + L2yB[frame]);
        ed_MoveTo(x + Lx[2], y + Ly[2]);
        ed_LineTo(x + L3xA[frame], y + L3yA[frame]);
        ed_LineTo(x + L3xB[frame], y + L3yB[frame]);
        ed_MoveTo(x + Lx[3], y + Ly[3]);
        ed_LineTo(x + L4xA[frame], y + L4yA[frame]);
        ed_LineTo(x + L4xB[frame], y + L4yB[frame]);
        ed_MoveTo(x - Lx[0], y + Ly[0]);
        ed_LineTo(x - L1xA[other], y + L1yA[other]);
        ed_LineTo(x - L1xB[other], y + L1yB[other]);
        ed_MoveTo(x - Lx[1], y + Ly[1]);
        ed_LineTo(x - L2xA[other], y + L2yA[other]);
        ed_LineTo(x - L2xB[other], y + L2yB[other]);
        ed_MoveTo(x - Lx[2], y + Ly[2]);
        ed_LineTo(x - L3xA[other], y + L3yA[other]);
        ed_LineTo(x - L3xB[other], y + L3yB[other]);
        ed_MoveTo(x - Lx[3], y + Ly[3]);
        ed_LineTo(x - L4xA[other], y + L4yA[other]);
        ed_LineTo(x - L4xB[other], y + L4yB[other]);
        break;
    case 1:
        ed_MoveTo(x + Dx[0], y + Dy[0]);
        ed_LineTo(x + D1xA[frame], y + D1yA[frame]);
        ed_LineTo(x + D1xB[frame], y + D1yB[frame]);
        ed_MoveTo(x + Dx[1], y + Dy[1]);
        ed_LineTo(x + D2xA[frame], y + D2yA[frame]);
        ed_LineTo(x + D2xB[frame], y + D2yB[frame]);
        ed_MoveTo(x + Dx[2], y + Dy[2]);
        ed_LineTo(x + D3xA[frame], y + D3yA[frame]);
        ed_LineTo(x + D3xB[frame], y + D3yB[frame]);
        ed_MoveTo(x + Dx[3], y + Dy[3]);
        ed_LineTo(x + D4xA[frame], y + D4yA[frame]);
        ed_LineTo(x + D4xB[frame], y + D4yB[frame]);
        ed_MoveTo(x - Dy[0], y - Dx[0]);
        ed_LineTo(x - D1yA[other], y - D1xA[other]);
        ed_LineTo(x - D1yB[other], y - D1xB[other]);
        ed_MoveTo(x - Dy[1], y - Dx[1]);
        ed_LineTo(x - D2yA[other], y - D2xA[other]);
        ed_LineTo(x - D2yB[other], y - D2xB[other]);
        ed_MoveTo(x - Dy[2], y - Dx[2]);
        ed_LineTo(x - D3yA[other], y - D3xA[other]);
        ed_LineTo(x - D3yB[other], y - D3xB[other]);
        ed_MoveTo(x - Dy[3], y - Dx[3]);
        ed_LineTo(x - D4yA[other], y - D4xA[other]);
        ed_LineTo(x - D4yB[other], y - D4xB[other]);
        break;
    case 2:
        ed_MoveTo(x - Ly[0], y + Lx[0]);
        ed_LineTo(x - L1yA[frame], y + L1xA[frame]);
        ed_LineTo(x - L1yB[frame], y + L1xB[frame]);
        ed_MoveTo(x - Ly[1], y + Lx[1]);
        ed_LineTo(x - L2yA[frame], y + L2xA[frame]);
        ed_LineTo(x - L2yB[frame], y + L2xB[frame]);
        ed_MoveTo(x - Ly[2], y + Lx[2]);
        ed_LineTo(x - L3yA[frame], y + L3xA[frame]);
        ed_LineTo(x - L3yB[frame], y + L3xB[frame]);
        ed_MoveTo(x - Ly[3], y + Lx[3]);
        ed_LineTo(x - L4yA[frame], y + L4xA[frame]);
        ed_LineTo(x - L4yB[frame], y + L4xB[frame]);
        ed_MoveTo(x - Ly[0], y - Lx[0]);
        ed_LineTo(x - L1yA[other], y - L1xA[other]);
        ed_LineTo(x - L1yB[other], y - L1xB[other]);
        ed_MoveTo(x - Ly[1], y - Lx[1]);
        ed_LineTo(x - L2yA[other], y - L2xA[other]);
        ed_LineTo(x - L2yB[other], y - L2xB[other]);
        ed_MoveTo(x - Ly[2], y - Lx[2]);
        ed_LineTo(x - L3yA[other], y - L3xA[other]);
        ed_LineTo(x - L3yB[other], y - L3xB[other]);
        ed_MoveTo(x - Ly[3], y - Lx[3]);
        ed_LineTo(x - L4yA[other], y - L4xA[other]);
        ed_LineTo(x - L4yB[other], y - L4xB[other]);
        break;
    case 3:
        ed_MoveTo(x + Dx[0], y - Dy[0]);
        ed_LineTo(x + D1xA[frame], y - D1yA[frame]);
        ed_LineTo(x + D1xB[frame], y - D1yB[frame]);
        ed_MoveTo(x + Dx[1], y - Dy[1]);
        ed_LineTo(x + D2xA[frame], y - D2yA[frame]);
        ed_LineTo(x + D2xB[frame], y - D2yB[frame]);
        ed_MoveTo(x + Dx[2], y - Dy[2]);
        ed_LineTo(x + D3xA[frame], y - D3yA[frame]);
        ed_LineTo(x + D3xB[frame], y - D3yB[frame]);
        ed_MoveTo(x + Dx[3], y - Dy[3]);
        ed_LineTo(x + D4xA[frame], y - D4yA[frame]);
        ed_LineTo(x + D4xB[frame], y - D4yB[frame]);
        ed_MoveTo(x - Dy[0], y + Dx[0]);
        ed_LineTo(x - D1yA[other], y + D1xA[other]);
        ed_LineTo(x - D1yB[other], y + D1xB[other]);
        ed_MoveTo(x - Dy[1], y + Dx[1]);
        ed_LineTo(x - D2yA[other], y + D2xA[other]);
        ed_LineTo(x - D2yB[other], y + D2xB[other]);
        ed_MoveTo(x - Dy[2], y + Dx[2]);
        ed_LineTo(x - D3yA[other], y + D3xA[other]);
        ed_LineTo(x - D3yB[other], y + D3xB[other]);
        ed_MoveTo(x - Dy[3], y + Dx[3]);
        ed_LineTo(x - D4yA[other], y + D4xA[other]);
        ed_LineTo(x - D4yB[other], y + D4xB[other]);
        break;
    case 4:
        ed_MoveTo(x - Lx[0], y - Ly[0]);
        ed_LineTo(x - L1xA[frame], y - L1yA[frame]);
        ed_LineTo(x - L1xB[frame], y - L1yB[frame]);
        ed_MoveTo(x - Lx[1], y - Ly[1]);
        ed_LineTo(x - L2xA[frame], y - L2yA[frame]);
        ed_LineTo(x - L2xB[frame], y - L2yB[frame]);
        ed_MoveTo(x - Lx[2], y - Ly[2]);
        ed_LineTo(x - L3xA[frame], y - L3yA[frame]);
        ed_LineTo(x - L3xB[frame], y - L3yB[frame]);
        ed_MoveTo(x - Lx[3], y - Ly[3]);
        ed_LineTo(x - L4xA[frame], y - L4yA[frame]);
        ed_LineTo(x - L4xB[frame], y - L4yB[frame]);
        ed_MoveTo(x + Lx[0], y - Ly[0]);
        ed_LineTo(x + L1xA[other], y - L1yA[other]);
        ed_LineTo(x + L1xB[other], y - L1yB[other]);
        ed_MoveTo(x + Lx[1], y - Ly[1]);
        ed_LineTo(x + L2xA[other], y - L2yA[other]);
        ed_LineTo(x + L2xB[other], y - L2yB[other]);
        ed_MoveTo(x + Lx[2], y - Ly[2]);
        ed_LineTo(x + L3xA[other], y - L3yA[other]);
        ed_LineTo(x + L3xB[other], y - L3yB[other]);
        ed_MoveTo(x + Lx[3], y - Ly[3]);
        ed_LineTo(x + L4xA[other], y - L4yA[other]);
        ed_LineTo(x + L4xB[other], y - L4yB[other]);
        break;
    case 5:
        ed_MoveTo(x - Dx[0], y - Dy[0]);
        ed_LineTo(x - D1xA[frame], y - D1yA[frame]);
        ed_LineTo(x - D1xB[frame], y - D1yB[frame]);
        ed_MoveTo(x - Dx[1], y - Dy[1]);
        ed_LineTo(x - D2xA[frame], y - D2yA[frame]);
        ed_LineTo(x - D2xB[frame], y - D2yB[frame]);
        ed_MoveTo(x - Dx[2], y - Dy[2]);
        ed_LineTo(x - D3xA[frame], y - D3yA[frame]);
        ed_LineTo(x - D3xB[frame], y - D3yB[frame]);
        ed_MoveTo(x - Dx[3], y - Dy[3]);
        ed_LineTo(x - D4xA[frame], y - D4yA[frame]);
        ed_LineTo(x - D4xB[frame], y - D4yB[frame]);
        ed_MoveTo(x + Dy[0], y + Dx[0]);
        ed_LineTo(x + D1yA[other], y + D1xA[other]);
        ed_LineTo(x + D1yB[other], y + D1xB[other]);
        ed_MoveTo(x + Dy[1], y + Dx[1]);
        ed_LineTo(x + D2yA[other], y + D2xA[other]);
        ed_LineTo(x + D2yB[other], y + D2xB[other]);
        ed_MoveTo(x + Dy[2], y + Dx[2]);
        ed_LineTo(x + D3yA[other], y + D3xA[other]);
        ed_LineTo(x + D3yB[other], y + D3xB[other]);
        ed_MoveTo(x + Dy[3], y + Dx[3]);
        ed_LineTo(x + D4yA[other], y + D4xA[other]);
        ed_LineTo(x + D4yB[other], y + D4xB[other]);
        break;
    case 6:
        ed_MoveTo(x + Ly[0], y - Lx[0]);
        ed_LineTo(x + L1yA[frame], y - L1xA[frame]);
        ed_LineTo(x + L1yB[frame], y - L1xB[frame]);
        ed_MoveTo(x + Ly[1], y - Lx[1]);
        ed_LineTo(x + L2yA[frame], y - L2xA[frame]);
        ed_LineTo(x + L2yB[frame], y - L2xB[frame]);
        ed_MoveTo(x + Ly[2], y - Lx[2]);
        ed_LineTo(x + L3yA[frame], y - L3xA[frame]);
        ed_LineTo(x + L3yB[frame], y - L3xB[frame]);
        ed_MoveTo(x + Ly[3], y - Lx[3]);
        ed_LineTo(x + L4yA[frame], y - L4xA[frame]);
        ed_LineTo(x + L4yB[frame], y - L4xB[frame]);
        ed_MoveTo(x + Ly[0], y + Lx[0]);
        ed_LineTo(x + L1yA[other], y + L1xA[other]);
        ed_LineTo(x + L1yB[other], y + L1xB[other]);
        ed_MoveTo(x + Ly[1], y + Lx[1]);
        ed_LineTo(x + L2yA[other], y + L2xA[other]);
        ed_LineTo(x + L2yB[other], y + L2xB[other]);
        ed_MoveTo(x + Ly[2], y + Lx[2]);
        ed_LineTo(x + L3yA[other], y + L3xA[other]);
        ed_LineTo(x + L3yB[other], y + L3xB[other]);
        ed_MoveTo(x + Ly[3], y + Lx[3]);
        ed_LineTo(x + L4yA[other], y + L4xA[other]);
        ed_LineTo(x + L4yB[other], y + L4xB[other]);
        break;
    case 7:
        ed_MoveTo(x - Dx[0], y + Dy[0]);
        ed_LineTo(x - D1xA[frame], y + D1yA[frame]);
        ed_LineTo(x - D1xB[frame], y + D1yB[frame]);
        ed_MoveTo(x - Dx[1], y + Dy[1]);
        ed_LineTo(x - D2xA[frame], y + D2yA[frame]);
        ed_LineTo(x - D2xB[frame], y + D2yB[frame]);
        ed_MoveTo(x - Dx[2], y + Dy[2]);
        ed_LineTo(x - D3xA[frame], y + D3yA[frame]);
        ed_LineTo(x - D3xB[frame], y + D3yB[frame]);
        ed_MoveTo(x - Dx[3], y + Dy[3]);
        ed_LineTo(x - D4xA[frame], y + D4yA[frame]);
        ed_LineTo(x - D4xB[frame], y + D4yB[frame]);
        ed_MoveTo(x + Dy[0], y - Dx[0]);
        ed_LineTo(x + D1yA[other], y - D1xA[other]);
        ed_LineTo(x + D1yB[other], y - D1xB[other]);
        ed_MoveTo(x + Dy[1], y - Dx[1]);
        ed_LineTo(x + D2yA[other], y - D2xA[other]);
        ed_LineTo(x + D2yB[other], y - D2xB[other]);
        ed_MoveTo(x + Dy[2], y - Dx[2]);
        ed_LineTo(x + D3yA[other], y - D3xA[other]);
        ed_LineTo(x + D3yB[other], y - D3xB[other]);
        ed_MoveTo(x + Dy[3], y - Dx[3]);
        ed_LineTo(x + D4yA[other], y - D4xA[other]);
        ed_LineTo(x + D4yB[other], y - D4xB[other]);
        break;
    }
}

int far BalloonIsVisible(int plane, int x, int y)
{
    if (plane == MapPlane && x >= MapPnt.x && x < MapPnt.x + editWidth &&
        y - 3 >= MapPnt.y && y < MapPnt.y + editHeight)
        return 1;
    return 0;
}

void far EggBalloons(int x, int y, int plane)
{
    if (EggBalloonCnt != 0)
        return;
    if (!BalloonIsVisible(plane, x, y))
        return;
    if (CurEggPnt.x == x && CurEggPnt.y == y && CurEggPlane == plane) {
        EggBalloonCnt++;
        return;
    }
    LastEggPnt.x = x;
    LastEggPnt.y = y;
    LastEggPlane = plane;
}

void far FightBalloons(int x, int y, int plane)
{
    if (FightBalloonCnt != 0)
        return;
    if (!BalloonIsVisible(plane, x, y))
        return;
    if (CurFightPnt.x == x && CurFightPnt.y == y && CurFightPlane == plane) {
        FightBalloonCnt++;
        return;
    }
    LastFightPnt.x = x;
    LastFightPnt.y = y;
    LastFightPlane = plane;
}

void far QueenBalloons(int x, int y, int plane)
{
    if (QueenBalloonCnt != 0)
        return;
    if (!BalloonIsVisible(plane, x, y))
        return;
    if (CurQueenPnt.x == x && CurQueenPnt.y == y && CurQueenPlane == plane) {
        QueenBalloonCnt++;
        return;
    }
    LastQueenPnt.x = x;
    LastQueenPnt.y = y;
    LastQueenPlane = plane;
}

void far RestBalloons(int x, int y, int plane)
{
    if (RestBalloonCnt != 0)
        return;
    if (!BalloonIsVisible(plane, x, y))
        return;
    if (CurRestPnt.x == x && CurRestPnt.y == y && CurRestPlane == plane) {
        RestBalloonCnt++;
        return;
    }
    LastRestPnt.x = x;
    LastRestPnt.y = y;
    LastRestPlane = plane;
}

void far AddMsgBalloon(int x, int y, int plane, int style, char far *msg)
{
    int tx;
    int ty;

    if (style == BALLOON_SPIDER_PIXELS) {
        tx = x / tileWidth;
        ty = y / tileHeight;
    } else {
        tx = x;
        ty = y;
    }
    if (CurBalloonCnt >= 6)
        return;
    if (!BalloonIsVisible(plane, tx, ty))
        return;
    CurBalloonPnts[CurBalloonCnt].x = style == BALLOON_SPIDER_PIXELS ? x : tileWidth * x + 8;
    CurBalloonPnts[CurBalloonCnt].y = style == BALLOON_SPIDER_PIXELS ? y : tileHeight * y + 8;
    CurBalloonPlane[CurBalloonCnt] = plane;
    CurBalloonFlags[CurBalloonCnt] = style;
    CurBalloonMsgs[CurBalloonCnt] = msg;
    CurBalloonCnt++;
}

void far DrawCurBalloons(void)
{
    if (!OptionStates[5] || ELayerMode != EDIT_SCENT_NONE)
        goto invalidate;
    if (FightBalloonCnt == 0 && LastFightPnt.x >= 0 && LastFightPnt.y >= 0) {
        CurFightPnt = LastFightPnt;
        CurFightPlane = LastFightPlane;
        FightBalloonCnt++;
        RFightBalloonTicks = 0;
        BFightBalloonTicks = 0;
    }
    if (FightBalloonCnt > 0) {
        if (GamePaused == GAME_RUNNING) {
            if (BFightBalloonTicks < TickCount()) {
                BFightBalloonTicks = TickCount() + SRand32() + 60;
                if (SRand2() == 0) {
                    WantBFightBalloon = 1;
                    if (BFightMsgs[++BFightBalloonIndex] == 0)
                        BFightBalloonIndex = 0;
                } else
                    WantBFightBalloon = 0;
            }
            if (RFightBalloonTicks < TickCount()) {
                RFightBalloonTicks = TickCount() + SRand32() + 60;
                if (SRand2() == 0) {
                    WantRFightBalloon = 1;
                    if (RFightMsgs[++RFightBalloonIndex] == 0)
                        RFightBalloonIndex = 0;
                } else
                    WantRFightBalloon = 0;
            }
        }
        if (WantBFightBalloon)
            AddMsgBalloon(CurFightPnt.x, CurFightPnt.y, CurFightPlane, BALLOON_BLACK_FIGHT, BFightMsgs[BFightBalloonIndex]);
        if (WantRFightBalloon)
            AddMsgBalloon(CurFightPnt.x, CurFightPnt.y, CurFightPlane, BALLOON_RED_FIGHT, RFightMsgs[RFightBalloonIndex]);
    }
    if (EggBalloonCnt == 0)
        if (LastEggPnt.x >= 0)
            if (LastEggPnt.y >= 0) {
                CurEggPnt = LastEggPnt;
                CurEggPlane = LastEggPlane;
                EggBalloonCnt++;
                EggBalloonTicks = 0;
                WantEggBalloon = 0;
            }
    if (EggBalloonCnt > 0) {
        if (GamePaused == GAME_RUNNING)
            if (EggBalloonTicks < TickCount()) {
                EggBalloonTicks = TickCount() + SRand32() + 170;
                if (SRand4() == 0) {
                    WantEggBalloon = 1;
                    if (EggMsgs[++EggBalloonIndex] == 0)
                        EggBalloonIndex = 0;
                } else
                    WantEggBalloon = 0;
            }
        if (WantEggBalloon)
            AddMsgBalloon(CurEggPnt.x, CurEggPnt.y, CurEggPlane, BALLOON_EGG_QUEEN_REST, EggMsgs[EggBalloonIndex]);
    }
    if (QueenBalloonCnt == 0 && LastQueenPnt.x >= 0 && LastQueenPnt.y >= 0) {
        CurQueenPnt = LastQueenPnt;
        CurQueenPlane = LastQueenPlane;
        QueenBalloonCnt++;
        QueenBalloonTicks = 0;
        WantQueenBalloon = 0;
    }
    if (QueenBalloonCnt > 0) {
        if (GamePaused == GAME_RUNNING && QueenBalloonTicks < TickCount()) {
            QueenBalloonTicks = TickCount() + SRand32() + 180;
            if (SRand4() == 0) {
                WantQueenBalloon = 1;
                if (QueenMsgs[++QueenBalloonIndex] == 0)
                    QueenBalloonIndex = 0;
            } else
                WantQueenBalloon = 0;
        }
        if (WantQueenBalloon)
            AddMsgBalloon(CurQueenPnt.x, CurQueenPnt.y, CurQueenPlane, BALLOON_EGG_QUEEN_REST, QueenMsgs[QueenBalloonIndex]);
    }
    if (RestBalloonCnt == 0 && LastRestPnt.x >= 0 && LastRestPnt.y >= 0) {
        CurRestPnt = LastRestPnt;
        CurRestPlane = LastRestPlane;
        RestBalloonCnt++;
        RestBalloonTicks = 0;
        WantRestBalloon = 0;
    }
    if (RestBalloonCnt > 0) {
        if (GamePaused == GAME_RUNNING && RestBalloonTicks < TickCount()) {
            RestBalloonTicks = TickCount() + SRand64() + 120;
            if (SRand2() == 0) {
                WantRestBalloon = 1;
                if (RestMsgs[++RestBalloonIndex] == 0)
                    RestBalloonIndex = 0;
            } else
                WantRestBalloon = 0;
        }
        if (WantRestBalloon)
            AddMsgBalloon(CurRestPnt.x, CurRestPnt.y, CurRestPlane, BALLOON_EGG_QUEEN_REST, RestMsgs[RestBalloonIndex]);
    }
invalidate:
    if (CurBalloonCnt > 0)
        InvalidUpdateEdit();
}

void far EditMsgBalloon(int x, int y, int plane, int style, char far *msg)
{
    char line1[256];
    char line2[256];

    if (BalloonIsVisible(plane, (x >> 4) + MapPnt.x, (y >> 4) + MapPnt.y) && msg != 0) {
        line2[0] = 0;
        line1[0] = 0;
    }
}

void far PreDrawBalloons(void)
{
    DrawCurBalloons();
}

void far DrawBalloons(void)
{
    int idx;
    int col;
    int ty;
    int by, bx, plane;
    int shown;
    Pnt pos;
    Handle hs[1];
    Bits buf = theEditBufPtr;
    struct Bitmap far *pic;
    struct Rect r;
    Handle h;
    int i;
    int row;
    font_SetFont(2);
    balTileRect.left = 500;
    for (i = 0, shown = 0; i < CurBalloonCnt; i++) {
        if (shown >= 1 || CurBalloonMsgs[i] == 0)
            break;
        plane = CurBalloonPlane[i];
        pos = CurBalloonPnts[i];
        if (!BalloonIsVisible(plane, pos.x / tileWidth, pos.y / tileHeight))
            continue;
        shown++;
        hs[i] = h = MakeBalloon(CurBalloonMsgs[i], 0);
        pic = mem_Lock(h);
        pos.x += 4;
        pos.y -= pic->height + 4;
        by = pos.y;
        bx = pos.x;
        pos.x -= MapPnt.x * tileWidth;
        pos.y -= MapPnt.y * tileHeight;
        if (!(displayType & 1)) {
            if (!(pic->flags & 0x80))
                ConvertMaskBitmap2(buf, (Bits)((long)pic + 12), tileHeight * editHeight,
                                 tileWidth * editWidth, pic->height, pic->width,
                                 pos.x, tileHeight * editHeight - pic->height - pos.y);
            else
                CopyMaskBitmap2(buf, (Bits)((long)pic + 12), tileHeight * editHeight,
                                 tileWidth * editWidth, pic->height, pic->width,
                                 pos.x, tileHeight * editHeight - pic->height - pos.y);
        } else
            CopyMonoMaskBitmap(buf, (Bits)((long)pic + 12), tileHeight * editHeight,
                             tileWidth * editWidth, pic->height, pic->width,
                             pos.x, tileHeight * editHeight - pic->height - pos.y);
        r.left = pos.x + editTileRect.left;
        r.top = pos.y + editTileRect.top;
        r.right = r.left + pic->width;
        r.bottom = r.top + pic->height;
        InvalidateRect(win_hwnd[0], &r, 0);
        for (row = 0, ty = by / tileHeight - MapPnt.y;
             row <= (int)((pic->height + tileHeight - 1) / tileHeight); row++, ty++) {
            idx = ty * editWidth + bx / tileWidth - MapPnt.x;
            for (col = 0; col <= (int)((pic->width + tileWidth - 1) / tileWidth); col++, idx++)
                if (idx >= 0 && idx < editWidth * editHeight)
                    lifeCache[idx] = -1;
        }
        mem_Unlock(h);
        mem_Free(h);
    }
    font_SetFont(0);
    CurBalloonCnt = 0;
}

void far DoEditScrollLine(char c)
{
    Bits buf;

    if (!(displayType & 1)) {
        buf = mem_Lock(editBuf);
        switch (c) {
        case 'u':
            EditScrollUpColor(buf, groundCache, lifeCache, editHeight, editWidth, tileHeight, tileWidth);
            break;
        case 'd':
            EditScrollDownColor(buf, groundCache, lifeCache, editHeight, editWidth, tileHeight, tileWidth);
            break;
        case 'l':
            EditScrollLeftColor(buf, groundCache, lifeCache, editHeight, editWidth, tileHeight, tileWidth);
            break;
        case 'r':
            EditScrollRightColor(buf, groundCache, lifeCache, editHeight, editWidth, tileHeight, tileWidth);
            break;
        }
        mem_Unlock(editBuf);
        UpdateEditBuffers();
        InvalidateRect(win_hwnd[0], (void far *)0, 0);
        UpdateWindow(win_hwnd[0]);
    } else {
        UpdateEdit();
    }

    if (win_IsWinOpen(0x100)) {
        MSClipStart(win_hwnd[1]);
        EraseMapCursor();
        DrawMapCursor();
        MSClipEnd();
    }
}

void far DoEditScroll(int hwnd, int message, int code, int pos)
{
    int update = 0;
    int lo, hi;

    if (message == 0x114)
        GetScrollRange(hwnd, 0, &lo, &hi);
    else
        GetScrollRange(hwnd, 1, &lo, &hi);
    switch (code) {
    case 0:
        if (message == 0x114) {
            if (MapPnt.x > lo) {
                SetScrollPos(hwnd, 0, --MapPnt.x, 1);

                if (win_IsWinInFront(0) && win_IsWinExposed(0)) {
                    editBufInvalidFlag = 1;
                    EditScrollLeftAsm(groundCache, lifeCache, editHeight, editWidth);
                    scrollBarFlag = update = 1;
                } else {
                    DoEditScrollLine('l');
                }
            }
        } else {
            if (MapPnt.y > lo) {
                SetScrollPos(hwnd, 1, --MapPnt.y, 1);
                update = 1;
                if (win_IsWinInFront(0) && win_IsWinExposed(0)) {
                    editBufInvalidFlag = 1;
                    EditScrollUpAsm(groundCache, lifeCache, editHeight, editWidth);
                    scrollBarFlag = 1;
                } else {
                    DoEditScrollLine('u');
                }
            }
        }
        break;
    case 1:
        if (message == 0x114) {
            if (MapPnt.x < hi) {
                SetScrollPos(hwnd, 0, ++MapPnt.x, 1);
                update = 1;
                if (win_IsWinInFront(0) && win_IsWinExposed(0)) {
                    editBufInvalidFlag = 1;
                    EditScrollRightAsm(groundCache, lifeCache, editHeight, editWidth);
                    scrollBarFlag = 1;
                } else {
                    DoEditScrollLine('r');
                }
            }
        } else {
            if (MapPnt.y < hi) {
                SetScrollPos(hwnd, 1, ++MapPnt.y, 1);
                update = 1;
                if (win_IsWinInFront(0) && win_IsWinExposed(0)) {
                    editBufInvalidFlag = 1;
                    EditScrollDownAsm(groundCache, lifeCache, editHeight, editWidth);
                    scrollBarFlag = 1;
                } else {
                    DoEditScrollLine('d');
                }
            }
        }
        break;
    case 2:
        if (message == 0x114) {
            MapPnt.x -= editWidth;
            if (MapPnt.x < lo)
                MapPnt.x = lo;
            SetScrollPos(hwnd, 0, MapPnt.x, 1);
        } else {
            MapPnt.y -= editHeight;
            if (MapPnt.y < lo)
                MapPnt.y = lo;
            SetScrollPos(hwnd, 1, MapPnt.y, 1);
        }
        update = 1;
        break;
    case 3:
        if (message == 0x114) {
            MapPnt.x += editWidth;
            if (MapPnt.x > hi)
                MapPnt.x = hi;
            SetScrollPos(hwnd, 0, MapPnt.x, 1);
        } else {
            MapPnt.y += editHeight;
            if (MapPnt.y > hi)
                MapPnt.y = hi;
            SetScrollPos(hwnd, 1, MapPnt.y, 1);
        }
        update = 1;
        break;
    case 4:
    case 5:
        if (OptionStates[0] || code == 4) {
            if (message == 0x114) {
                if (MapPnt.x != pos) update = 1; else update = 0;
                MapPnt.x = pos;
                if (code == 4)
                    SetScrollPos(hwnd, 0, pos, 1);
            } else {
                if (MapPnt.y != pos) update = 1; else update = 0;
                MapPnt.y = pos;
                if (code == 4)
                    SetScrollPos(hwnd, 1, pos, 1);
            }
        }
        break;
    case 6:
        MapPnt.x = MapPnt.y = lo;
        SetScrollPos(hwnd, 1, lo, 1);
        SetScrollPos(hwnd, 0, lo, 1);
        update = 1;
        break;
    case 7:
        MapPnt.x = MapPnt.y = hi;
        SetScrollPos(hwnd, 1, hi, 1);
        SetScrollPos(hwnd, 0, MapPnt.y, 1);
        update = 1;
        break;
    }
    if (update) {
        UpdateEdit();
        if (win_IsWinOpen(0x100)) {
            MSClipStart(win_hwnd[1]);
            EraseMapCursor();
            DrawMapCursor();
            MSClipEnd();
        }
    }
    scrollBarFlag = 0;
    if (TutLesson == 50)
        LessonTemp = 1;
}

static int near lastMode = -1, near lastEditHeight = -1, near lastEditWidth = -1;

void far ResetEditScrollRange(void)
{
    if (win_hwnd[0] == 0)
        return;

    if (MapMode != lastMode || lastEditHeight != editHeight || lastEditWidth != editWidth) {
        SetScrollRange(win_hwnd[0], 1, 0, 0x40 - editHeight, 1);
        if (MapMode != 2 && MapMode != 3)
            SetScrollRange(win_hwnd[0], 0, 0, 0x80 - editWidth, 1);
        else
            SetScrollRange(win_hwnd[0], 0, 0, 0x40 - editWidth, 1);
        lastMode = MapMode;
        lastEditHeight = editHeight;
        lastEditWidth = editWidth;
    }

    if (GetScrollPos(win_hwnd[0], 0) != MapPnt.x)
        SetScrollPos(win_hwnd[0], 0, MapPnt.x, 1);
    if (GetScrollPos(win_hwnd[0], 1) != MapPnt.y)
        SetScrollPos(win_hwnd[0], 1, MapPnt.y, 1);
}

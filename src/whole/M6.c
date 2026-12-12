/* SIMANT_MODULE, 0001:6A38. Shared constants from DOS S22 headers. */
#define GAME_TOOL_NORMAL -1
#define GAME_TOOL_LIFE_TRANSFER 10
#define GAME_TOOL_SPIDER_TARGET 11
#define MAP_PLANE_YARD 0
#define MAP_PLANE_SURFACE 1
#define OPTION_SOUND_EFFECTS 2
#define OPTION_EVENTS 3
#define EDIT_SCENT_NONE -1
#define EDIT_SCENT_ALARM 0
#define YELLOW_CMD_HELP 0
#define YELLOW_CMD_RECRUIT_FIVE 1
#define YELLOW_CMD_RECRUIT_TEN 2
#define YELLOW_CMD_RECRUIT_THOUSAND 3
#define YELLOW_CMD_RELEASE 4
#define YELLOW_CMD_RELEASE_ALL 5
#define YELLOW_CMD_EXCHANGE_BODY 6
#define YELLOW_CMD_TOGGLE_ALARM 7
#define YELLOW_CMD_QUEEN_DROP_OR_LIFT 8
#define YELLOW_CMD_QUEEN_BECOME_WORKER 9
#define YELLOW_CMD_SPIDER_TARGET 10
#define YELLOW_CMD_SPIDER_HUNT 11
#define YELLOW_CMD_SPIDER_LASER 12
#define PROMPT_OUT_OF_BOUNDS 10
#define PROMPT_NO_BLACK_COLONY 19
#define PROMPT_SELECT_BLACK_COLONY 20
#define PROMPT_ANT_KILLED 23
#define GAME_TYPE_QUICK 1
#define GAME_TYPE_FULL 2
#define GAME_TYPE_EXPERIMENT 3
#define YARD_VIEW_STRATEGIC 2
#define SND_REJECT 0x1
#define SND_ACCEPT 0x2
#define SND_COMMAND_ACK 0xf
#define SND_EGG_ACTION 0x1c
#define SND_FIGHT 0x25
#define SND_ANT_LION_DIALOG 0x26
#define SND_RAIN 0x29
#define SND_YELLOW_DIALOG_FIRST_EFFECT 0x2a
#define SND_SPIDER_DIALOG_EFFECT 0x2d
#define SND_BIRTH_OR_FIGHT 0x31
#define SND_LASER 0x37
#define SONG_RETURN_TO_ANT 0x2afb
#define SONG_YELLOW_BIRTH 0x2afd
#define SONG_RECRUIT_FIVE 0x2b05
#define SONG_RECRUIT_TEN 0x2b06
#define SONG_RECRUIT_THOUSAND 0x2b07
#define SONG_RELEASE_RECRUITS 0x2b08
#define SONG_RELEASE_ALL_RECRUITS 0x2b09
#define SONG_YELLOW_BIRTH_INITIAL 0x4e20
#define SONG_YELLOW_BIRTH_REPLACEMENT 0x4e21
#define SONG_DEATH_VARIATION_BASE 0x4e27
#define EVENT_MOD_DOUBLE_CLICK_MASK 0x6000
#define PIC_NONE 0x0
#define PIC_YELLOW_DEATH_DIALOG 0x238c
#define PIC_YELLOW_BIRTH_DIALOG 0x238d
#define PIC_YELLOW_DIALOG_EATING 0x2396
#define PIC_YELLOW_DIALOG_EATING_OVERLAY 0x2397
#define PIC_DEATH_DROWNED 0x23be
#define PIC_DEATH_INSECTICIDE 0x23bf
#define PIC_DEATH_MOWER 0x23c0
#define PIC_DEATH_STARVED 0x23c2
#define PIC_DEATH_FOOT 0x23c3
#define PIC_DEATH_FIGHT_OR_ELECTROCUTION 0x23c4
#define PIC_ANT_LION_DIALOG_FRAME_BASE 0x23f0
#define STR_DEATH_ANTS 0x272a
#define STR_DEATH_MADNESS 0x272c
#define STR_DEATH_ATTACK_FAILED 0x272e
#define STR_DEATH_ENEMY_ATTACK 0x2730
#define STR_DEATH_FOOT 0x2732
#define STR_DEATH_MOWER 0x2734
#define STR_DEATH_DROWNED 0x2736
#define STR_DEATH_STARVED 0x2738
#define STR_DEATH_INSECTICIDE 0x273a
#define STR_DEATH_ELECTROCUTED 0x273d
#define STR_NO_BLACK_BREEDERS 0x2748
#define STR_SELECT_ANOTHER_COLONY 0x274a
#define STR_TRANSFERRED_TO_EXISTING_ANT 0x274b
#define WIN_EDIT 0x0
#define WIN_MAP 0x100
#define WIN_YARD 0x1900
#define WIN_ANIMATION_DIALOG 0x1a00
#define OBJ_ANIMATION_DIALOG_PICTURE (WIN_ANIMATION_DIALOG | 0x1)
#define OBJ_ANIMATION_DIALOG_PROMPT (WIN_ANIMATION_DIALOG | 0x2)

#define VK_BACK 8
#define VK_TAB 9
#define VK_SHIFT 0x10
#define VK_CONTROL 0x11
#define VK_HOME 0x24
#define VK_NUMPAD0 0x60
#define VK_NUMPAD1 0x61
#define VK_NUMPAD2 0x62
#define VK_NUMPAD3 0x63
#define VK_NUMPAD4 0x64

struct Event {
    int reserved[3];
    int modifiers;
    int h, v;
    unsigned code;
    int payload;
};

extern int far WinPrintf(char far *format, ...);
extern int far win_IsWinInFront(int win);
extern long far TickCount(void);
extern int far win_GetEvent(struct Event far *ev);
struct Rect { int left, top, right, bottom; };
struct Pt { int x, y; };

extern struct Rect far editTileRect;
extern int near tileWidth;
extern struct Pt far MapPnt;
extern int near tileHeight;
extern int far CurGameType;
extern void far processExp(int x, int y, int shift);
extern int far YellowDied;
extern int far CurGameTool;
extern int near MePlane;
extern int far IsItYellow(int plane, int x, int y);
extern int far myButton(void);
extern int far pascal GetAsyncKeyState(int key);
extern void far UpdateEdit(void);
extern int far AntMenu(struct Event far * ev);
extern int far GetLife(int plane, int x, int y);
extern void far CenterAnt(void);
extern int near MapPlane;
extern int far MagnifyMenu(int x, int y, int plane);
extern int far MeMode;
extern int far IsYellowAnt(int life);
extern int far FindAntIndex(int plane, int x, int y, int life);
extern int far MeTargIndex;
extern int near MeColor;
extern int far MeCmd;
extern int far MeTargLife;
extern int far MeTargLifePlane;
extern int far MeTargLifeX;
extern int far MeTargLifeY;
void far SetGoalsY(int plane, int x, int y);
extern int far MeMoveMe;
extern int far IsItDigable(int plane, int x, int y);
extern int far GetMap(int plane, int x, int y);
extern int far IsThisGrass(int plane, int tile);
extern int near MeType;
extern int far IsLiftable(int plane, int x, int y);
extern void far ExchangeLives(int plane, int x, int y);
void far processSpider(int x, int y, int mode);

/*
 * Translate an Edit click/double click into player movement, interaction, body exchange,
 * spider targeting or an Experimental action. Store goals/target identity and MeMoveMe;
 * that flag can admit simulation while paused.
 */
void far processEdit(struct Event far *ePtr)
{
    long t;
    int shift;
    int x;
    int y;
    int life;

    shift = (ePtr->modifiers & EVENT_MOD_DOUBLE_CLICK_MASK) != 0;
    WinPrintf("ePtr->mouse_flags=%x", ePtr->modifiers);
    if (!shift && win_IsWinInFront(WIN_EDIT)) {
        t = TickCount() + 6;
        while (TickCount() < t)
            ;
    }
    x = (ePtr->h - editTileRect.left) / tileWidth + MapPnt.x;
    y = (ePtr->v - editTileRect.top) / tileHeight + MapPnt.y;
    if (CurGameType == GAME_TYPE_EXPERIMENT) {
        processExp(x, y, shift);
        return;
    }
    if (YellowDied) YellowDied = 0;
    switch (CurGameTool) {
    case GAME_TOOL_NORMAL:
        if (!shift) {
            if (IsItYellow(MePlane, x, y) == 1) {
                if (myButton() == 1 && !(GetAsyncKeyState(VK_SHIFT) & 0x8000)) {
                    AntMenu(ePtr);
                    return;
                }
                if (GetLife(MePlane, x, y) != 0xfe) CenterAnt();
                return;
            }
            if (myButton() == 1 && !(GetAsyncKeyState(VK_SHIFT) & 0x8000) && MagnifyMenu(x, y, MapPlane) >= 0)
                return;
        } else if (MeMode == 0 && (life = GetLife(MapPlane, x, y)) >= 0
                   && (life & 0x7f) >= 8 && !IsYellowAnt(life)) {
            if ((MeTargIndex = FindAntIndex(MapPlane, x, y, life)) < 0)
                return;
            if ((MeColor ^ life) & 0x80)
                MeCmd = 3;
            else
                MeCmd = 4;
            MeTargLife = life;
            if (MapPlane == MAP_PLANE_YARD)
                MeTargLifePlane = 1;
            else
                MeTargLifePlane = MapPlane;
            MeTargLifeX = x;
            MeTargLifeY = y;
            SetGoalsY(MapPlane, x, y);
            MeMoveMe = 1;
            return;
        }
        if (MapPlane <= MAP_PLANE_SURFACE) {
            if (MeMode == 1) {
                processSpider(x, y, shift);
                return;
            }
            MeCmd = shift;
            SetGoalsY(MapPlane, x, y);
            MeMoveMe = 1;
            return;
        } else {
            if (MeMode != 0)
                return;
            if (shift == 1) {
                if (IsItDigable(MapPlane, x, y) == 1
                    || (MePlane >= 2 && y <= 0
                        && IsThisGrass(MapPlane, GetMap(MapPlane, x, y)) == 1))
                    MeCmd = 2;
                else if ((MeType & 8) || IsLiftable(MapPlane, x, y))
                    MeCmd = 1;
                else
                    MeCmd = 2;
            } else
                MeCmd = 0;
        }
        SetGoalsY(MapPlane, x, y);
        MeMoveMe = 1;
        return;
    case GAME_TOOL_LIFE_TRANSFER:
        UpdateEdit();
        ExchangeLives(MapPlane == MAP_PLANE_YARD ? 1 : MapPlane, x, y);
        return;
    case GAME_TOOL_SPIDER_TARGET:
        if (MapPlane <= MAP_PLANE_SURFACE && MeMode == 1)
            processSpider(x, y, shift);
        return;
    }
}

extern void far myBeginSound(int a, int b, int c);
extern unsigned char near displayType;
extern void far clip_Push(void);
extern int far win_IsWinOpen(int win);
extern int near win_hwnd[];
extern void far MSClipStart(int window);
extern void far MSClipEnd(void);
extern int far ConvColor(int color);
extern void far GLine(int x0, int y0, int x1, int y1, int color);
extern void far GBoxFill(int x0, int y0, int x1, int y1, int color);
extern void far pascal InvalidateRect(int window, struct Rect far *rect, int erase);
extern int far mapXsize;
extern struct Rect far mapTileRect;
extern int far mapYsize;
extern void far clip_Pop(void);

/*
 * Draw the spider laser in open surface views from pixel coordinates, request its sound
 * and invalidate those views; damage is handled by the caller.
 */
void far DoLaserFire(int x1, int y1, int x2, int y2)
{
    int sx;
    int sy;
    int ex;
    int ey;
    int originX;
    int originY;
    struct Rect dirty, dirtyMap;

    myBeginSound(SND_LASER, 0x8265, 0x3f);
    if (MapPlane == MAP_PLANE_SURFACE) {
        if (displayType == 2) {
            x2 = (3 * x2) / 4;
            y2 = (3 * y2) / 4;
            x1 = (3 * x1) / 4;
            y1 = (3 * y1) / 4;
        }
        clip_Push();
        if (win_IsWinOpen(WIN_EDIT)) {
            MSClipStart(win_hwnd[0]);
            originX = MapPnt.x * tileWidth - editTileRect.left;
            originX = -originX;
            originY = MapPnt.y * tileHeight - editTileRect.top;
            originY = -originY;
            ex = originX + x1;
            ey = originY + y1;
            sx = originX + x2;
            sy = originY + y2;
            GLine(ex, ey, sx, sy, ConvColor(3));
            GLine(ex + 1, ey + 1, sx + 1, sy + 1, ConvColor(3));
            GBoxFill(sx, sy, sx + 2, sy + 2, ConvColor(2));
            MSClipEnd();
            dirty.left = sx < ex ? sx : ex;
            dirty.top = sy < ey ? sy : ey;
            dirty.right = (sx > ex ? sx : ex) + 2;
            dirty.bottom = (sy > ey ? sy : ey) + 2;
            InvalidateRect(win_hwnd[0], &dirty, 0);
        }
        if (win_IsWinOpen(WIN_MAP)) {
            MSClipStart(win_hwnd[1]);
            sx = (x2 / tileWidth) * mapXsize + mapTileRect.left;
            sy = (y2 / tileHeight) * mapYsize + mapTileRect.top;
            ex = (x1 / tileWidth) * mapXsize + mapTileRect.left;
            ey = (y1 / tileHeight) * mapYsize + mapTileRect.top;
            GLine(ex, ey, sx, sy, ConvColor(3));
            GLine(ex + 1, ey + 1, sx + 1, sy + 1, ConvColor(3));
            GBoxFill(sx, sy, sx + 2, sy + 2, ConvColor(1) | 0x20);
            MSClipEnd();
            dirtyMap.left = sx < ex ? sx : ex;
            dirtyMap.top = sy < ey ? sy : ey;
            dirtyMap.right = (sx > ex ? sx : ex) + 2;
            dirtyMap.bottom = (sy > ey ? sy : ey) + 2;
            InvalidateRect(win_hwnd[1], &dirtyMap, 0);
        }
        clip_Pop();
    }
}

extern int far Starg;
extern int far StargLife;
extern int far SMode;
extern int far SuserX;
extern int far SuserY;
extern unsigned char near LifeA[64][64];
extern int far MeSMode;
extern void far EndTargetMode(void);

/*
 * Store a controlled-spider destination or resolve a clicked ant into a hunt target;
 * accepted explicit targeting sets MeSMode=6 and exits target mode.
 */
void far processSpider(int x, int y, int mode)
{
    int life;
    int idx;

    if (mode < 1 && CurGameTool != GAME_TOOL_SPIDER_TARGET) {
        Starg = -2;
        StargLife = -1;
        SMode = 0;
        SuserX = x;
        SuserY = y;
        MeCmd = mode;
        return;
    }
    life = LifeA[x][y];
    if (life != 0) {
        idx = FindAntIndex(1, x, y, life);
        if (idx >= 0) {
            StargLife = life;
            Starg = idx;
            SMode = 2;
            if (CurGameTool == GAME_TOOL_SPIDER_TARGET) {
                myBeginSound(SND_COMMAND_ACK, 0, 0x7e);
                MeSMode = 6;
                EndTargetMode();
            }
            return;
        }
    }
    if (CurGameTool == GAME_TOOL_SPIDER_TARGET) {
        myBeginSound(SND_REJECT, 0, 0x7e);
        return;
    }
    Starg = -2;
    StargLife = -1;
    SMode = 0;
    SuserX = x;
    SuserY = y;
    MeCmd = mode;
}

extern int far MeGoalPlane;
extern int near MeLocX;
extern int far MeLastX;
extern int far MeGoalX;
extern int far MeLastY;
extern int far MeGoalY;
extern int near MeLocY;
extern int far MeDis;
extern int far MePrevDis;
extern int far MeSteps;
extern int far MeCrazyCnt;

/*
 * Place the player's current, previous and goal coordinates on one plane, stop
 * movement/commands, clear distance/step counters and reset the madness counter to -2.
 */
void far ResetYellowVars(int plane, int x, int y)
{
    MePlane = plane;
    MeGoalPlane = MePlane;
    MeLocX = x;
    MeLastX = MeLocX;
    MeGoalX = MeLocX;
    MeLocY = y;
    MeLastY = MeLocY;
    MeGoalY = MeLocY;
    MeCmd = 0;
    MeMoveMe = 0;
    MeDis = 0;
    MePrevDis = 0;
    MeSteps = 0;
    MeCrazyCnt = -2;
}

/*
 * Store the player's goal tile and plane (Yard maps to surface), resetting MeCrazyCnt to
 * -2 without starting movement itself.
 */
void far SetGoalsY(int plane, int x, int y)
{
    if (plane == 0)
        MeGoalPlane = 1;
    else
        MeGoalPlane = plane;
    MeGoalX = x;
    MeGoalY = y;
    MeCrazyCnt = -2;
    if (plane >= 2 && y < 2) {
        if (x <= 0)
            x = 1;
        else if (x >= 63)
            x = 62;
        MeGoalX = x;
    }
}

extern int far OptionStates[];
extern void far StopSimulation(void);
extern void far RestartSimulation(void);
extern void far EndLifeTransferMode(void);
extern int near MeEgg;
extern int near MeDir;
extern void far SetMyLife(int plane, int x, int y, int type, int dir, int code);
extern void far ClearMyLife(int plane, int x, int y, int type, int dir);
extern void far GotoMyAnt(void);
extern void far DoEditAndMapUpdateDraw(void);
extern void far myBeginSong(unsigned int id, unsigned int arg);
extern int far mySongIsDone(void);
extern int far win_Events(void);
extern void far myDelay(long ticks);
extern void far SetLife(int plane, int x, int y, int value);
extern void far win_FlushEvents(void);
extern int far MeNestStarted;
extern void far SetMyHealth(int health);
extern long far MacTickCount(void);
extern void far DoEditUpdateDraw(void);
extern void far MakeBlkQueen(int x, int y, int dir);
extern int near CastePopB[6];
extern void far MakeRedQueen(int x, int y, int dir);
extern int near CastePopR[6];
extern int near BpopT;
extern int near RpopT;
extern int far mySoundIsDone(void);
extern void far SetSimCursor(int a);
void far YellowDialog(int bitmap, int promptIndex);

/*
 * Animate player hatching or queen replacement while committing egg/Life frames, player
 * reset/health and nest-start state; replacement also changes queen and caste/population
 * counts. Waits/redraws admit their usual logical presentation effects.
 */
void far YellowBirth(int plane, int x, int y, int type, int mode)
{
    long t;
    int save;
    int oldType;
    int i;

    StopSimulation();
    save = OptionStates[OPTION_SOUND_EFFECTS];
    oldType = MeType;
    OptionStates[OPTION_SOUND_EFFECTS] = 0;
    MeMode = 0;
    if (mode == 0) {
        MeEgg = 1;
        SetMyLife(plane, x, y, 0, MeDir, 0xff);
    } else {
        ClearMyLife(MePlane, MeLocX, MeLocY, MeType, MeDir);
        SetMyLife(MePlane, MeLocX, MeLocY, 0x60, MeDir, 0xff);
    }
    if (mode == 0) GotoMyAnt();

    DoEditAndMapUpdateDraw();
    if (mode != 0) {
        myBeginSong(SONG_YELLOW_BIRTH_INITIAL, 0x7e);
        t = TickCount() + 300;
        while (!mySongIsDone()) {
            if (TickCount() >= t || win_Events())
                break;
            myDelay(1L);
        }
        SetLife(plane, x, y, 1);
        DoEditAndMapUpdateDraw();
    }
    win_FlushEvents();
    OptionStates[OPTION_SOUND_EFFECTS] = save;
    myBeginSound(SND_EGG_ACTION, 0, 0x7e);
    myDelay(45L);
    ResetYellowVars(MePlane, MeLocX, MeLocY);
    MeNestStarted = 1;
    SetMyHealth(100);
    if (mode == 0)
        MeDir = oldType == 0x60 ? 2 : 6;
    for (i = 2; i <= 7; i++) {
        t = MacTickCount() + 10;
        if (mode == 0) {
            MeEgg = i;
            SetMyLife(MePlane, MeLocX, MeLocY, 0, MeDir, 0xff);
        } else
            SetLife(MePlane, x, y, i);
        DoEditUpdateDraw();
        while (MacTickCount() < t && !win_Events())
            myDelay(1L);
    }
    win_FlushEvents();
    if (mode != 0)
        while (!mySongIsDone())
            myDelay(5L);
    myBeginSound(SND_BIRTH_OR_FIGHT, 0, 0x7e);
    if (mode == 0) {
        SetMyLife(MePlane, MeLocX, MeLocY, type, MeDir, 0xff);
    } else {
        ClearMyLife(MePlane, MeLocX, MeLocY, MeType, MeDir);
        if (MePlane == 2) {
            MakeBlkQueen(MeLocX, MeLocY, MeDir);
            CastePopB[5]++;
        } else {
            MakeRedQueen(MeLocX, MeLocY, MeDir);
            CastePopR[5]++;
        }
        SetMyLife(MePlane, x, y, type, MeDir ^ 4, 0xff);
        if (MeColor == 0) {
            CastePopB[1]++;
            CastePopB[4]--;
            BpopT++;
        } else {
            CastePopR[1]++;
            CastePopR[4]--;
            RpopT++;
        }
    }
    DoEditUpdateDraw();
    while (!mySoundIsDone())
        myDelay(5L);
    if (mode != 0)
        myBeginSong(SONG_YELLOW_BIRTH_REPLACEMENT, 0x7e);
    else
        myBeginSong(SONG_YELLOW_BIRTH, 0x7e);
    SetSimCursor(0);
    YellowDialog(PIC_YELLOW_BIRTH_DIALOG, mode + 1);
    RestartSimulation();
}

extern void far SetDefaultWindPrompt(int mode);
extern int far DropMyObject(int plane, int x, int y, int tx, int ty);
extern signed char far UnCarryCaste[];
extern void far AnimYellowInsane(int plane, int x, int y, int dir, int type, int cause);
extern int far SRand1(unsigned range);
extern int far MeStartedFight;
extern void far PictStrnDialog(int pict, int strn, int flag);
extern void far SpiderDialog(void);
extern long far BAntsEaten;
extern void far AnimYellowFight(int plane, int x, int y, int dir, int type, int cause);
void far LionDialog(void);
extern long far BAntsKilled;
extern long far BAntsExpired;
extern void far UpdateEverything(void);
extern void far UnRecruit(int all);
extern int far MeDropAlarm;
void far SetAlarmDropState(int state, int quiet);
extern int far ListIndexB;
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) BlistT[];
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) BlistY[];
extern int far RebornY;
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) BlistX[];
extern int far RebornX;
extern unsigned char near LifeB[64][64];
extern int far ListIndexA;
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) AlistT[];
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) AlistY[];
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) AlistX[];
extern int far ListIndexR;
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) RlistT[];
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) RlistY[];
extern unsigned char __based(__segname("SIMANT_DATA_GROUP")) RlistX[];
extern unsigned char near LifeR[64][64];
extern int far IsGameOver;
extern int far BlackWon;
extern int near ColonyTotalBlack;
void far SpecialXfer(void);

/*
 * Record cause-specific losses, remove/release the old player and seek a black egg, then a
 * black adult in nest/surface/red-nest order, or end/transfer the game. Causes 0,1,2,5..9
 * each take one S(5) death-song draw; animations, SpiderDialog and redraws add their own
 * draws/state effects.
 */
void far YellowDeath(int cause)
{
    int save;
    int strn;
    int found;
    int i;
    int t;
    int life;

    StopSimulation();
    if (CurGameTool == GAME_TOOL_LIFE_TRANSFER)
        EndLifeTransferMode();
    else if (CurGameTool == GAME_TOOL_SPIDER_TARGET)
        EndTargetMode();
    SetSimCursor(6);
    SetDefaultWindPrompt(1);
    if (MeMode == 0 && (MeType & 8)) {
        save = OptionStates[OPTION_SOUND_EFFECTS];
        OptionStates[OPTION_SOUND_EFFECTS] = 0;
        if (!DropMyObject(MePlane, MeLocX, MeLocY, MeLocX, MeLocY))
            MeType = (MeType & 0x80) | (UnCarryCaste[(MeType & 0x78) >> 3] << 3);
        OptionStates[OPTION_SOUND_EFFECTS] = save;
    }
    GotoMyAnt();
    DoEditAndMapUpdateDraw();
    if (cause >= 7 && cause < 10)
        AnimYellowInsane(MePlane, MeLocX, MeLocY, MeDir, MeType, cause);
    SetSimCursor(0);
    switch (cause) {
    case 0:
        myBeginSong(SRand1(5) + SONG_DEATH_VARIATION_BASE, 0x7e);
        strn = MeStartedFight ? STR_DEATH_ATTACK_FAILED : STR_DEATH_ENEMY_ATTACK;
        if (OptionStates[OPTION_EVENTS])
            PictStrnDialog(PIC_DEATH_FIGHT_OR_ELECTROCUTION, strn, 1);
        break;
    case 1:
        if (OptionStates[OPTION_EVENTS])
            SpiderDialog();
        BAntsEaten++;
        myBeginSong(SRand1(5) + SONG_DEATH_VARIATION_BASE, 0x7e);
        AnimYellowFight(MePlane, MeLocX, MeLocY, MeDir, MeType, cause);
        break;
    case 2:
        if (OptionStates[OPTION_EVENTS])
            LionDialog();
        BAntsEaten++;
        myBeginSong(SRand1(5) + SONG_DEATH_VARIATION_BASE, 0x7e);
        AnimYellowFight(MePlane, MeLocX, MeLocY, MeDir, MeType, cause);
        break;
    case 3:
        myBeginSound(SND_REJECT, 0, 0x7e);
        if (OptionStates[OPTION_EVENTS])
            PictStrnDialog(PIC_NONE, STR_DEATH_ANTS, 1);
        BAntsKilled++;
        break;
    case 4:
        myBeginSound(SND_REJECT, 0, 0x7e);
        if (OptionStates[OPTION_EVENTS])
            PictStrnDialog(PIC_NONE, STR_DEATH_MADNESS, 1);
        BAntsKilled++;
        break;
    case 5:
        myBeginSong(SRand1(5) + SONG_DEATH_VARIATION_BASE, 0x7e);
        if (OptionStates[OPTION_EVENTS])
            PictStrnDialog(PIC_DEATH_FOOT, STR_DEATH_FOOT, 1);
        BAntsKilled++;
        break;
    case 6:
        myBeginSong(SRand1(5) + SONG_DEATH_VARIATION_BASE, 0x7e);
        if (OptionStates[OPTION_EVENTS])
            PictStrnDialog(PIC_DEATH_MOWER, STR_DEATH_MOWER, 1);
        BAntsKilled++;
        break;
    case 7:
        myBeginSong(SRand1(5) + SONG_DEATH_VARIATION_BASE, 0x7e);
        if (OptionStates[OPTION_EVENTS])
            PictStrnDialog(PIC_DEATH_DROWNED, STR_DEATH_DROWNED, 1);
        BAntsKilled++;
        break;
    case 8:
        myBeginSong(SRand1(5) + SONG_DEATH_VARIATION_BASE, 0x7e);
        if (OptionStates[OPTION_EVENTS])
            PictStrnDialog(PIC_DEATH_STARVED, STR_DEATH_STARVED, 1);
        BAntsExpired++;
        break;
    case 9:
        myBeginSong(SRand1(5) + SONG_DEATH_VARIATION_BASE, 0x7e);
        if (OptionStates[OPTION_EVENTS])
            PictStrnDialog(PIC_DEATH_INSECTICIDE, STR_DEATH_INSECTICIDE, 1);
        BAntsKilled++;
        break;
    case 10:
        BAntsKilled++;
        AnimYellowFight(MePlane, MeLocX, MeLocY, MeDir, MeType, 10);
        if (OptionStates[OPTION_EVENTS])
            PictStrnDialog(PIC_DEATH_FIGHT_OR_ELECTROCUTION, STR_DEATH_ELECTROCUTED, 1);
        break;
    }
    if (cause >= 1 && cause <= 2)
        YellowDialog(PIC_YELLOW_DEATH_DIALOG, 0);
    UpdateEverything();
    if (MeMode == 0)
        ClearMyLife(MePlane, MeLocX, MeLocY, MeType, MeDir);
    SetSimCursor(6);
    UnRecruit(1);
    if (MeDropAlarm)
        SetAlarmDropState(0, 1);
    found = 0;
    i = ListIndexB;
    while (i >= 0) {
        t = BlistT[i];
        if (t != 0 && t < 8) {
            LifeB[RebornX = BlistX[i]][RebornY = BlistY[i]] = BlistT[i] = 0;
            found = 1;
            MePlane = 2;
            break;
        }
        i--;
    }
    if (!found) {
        i = ListIndexB;
        while (i >= 0) {
            t = BlistT[i];
            if (t != 0 && t > 7 && t < 0x68) {
                RebornX = BlistX[i];
                RebornY = BlistY[i];
                life = BlistT[i];
                LifeB[RebornX][RebornY] = BlistT[i] = 0;
                found = 2;
                MePlane = found;
                break;
            }
            i--;
        }
    }
    if (!found) {
        i = ListIndexA;
        while (i >= 0) {
            t = AlistT[i];
            if (t != 0 && t > 7 && t < 0x68) {
                RebornX = AlistX[i];
                RebornY = AlistY[i];
                life = AlistT[i];
                LifeA[RebornX][RebornY] = AlistT[i] = 0;
                found = 2;
                MePlane = 1;
                break;
            }
            i--;
        }
    }
    if (!found) {
        i = ListIndexR;
        while (i >= 0) {
            t = RlistT[i];
            if (t != 0 && t > 7 && t < 0x68) {
                RebornX = RlistX[i];
                RebornY = RlistY[i];
                life = RlistT[i];
                LifeR[RebornX][RebornY] = RlistT[i] = 0;
                found = 2;
                MePlane = 3;
                break;
            }
            i--;
        }
    }
    if (!found) {
        RestartSimulation();
        if (CurGameType <= GAME_TYPE_QUICK) {
            IsGameOver = 1;
            BlackWon = 0;
            return;
        } else if (CurGameType == GAME_TYPE_FULL) {
            if (ColonyTotalBlack < 2) {
                IsGameOver = 1;
                BlackWon = 0;
                PictStrnDialog(PIC_NONE, STR_NO_BLACK_BREEDERS, 1);
            } else {
                PictStrnDialog(PIC_NONE, STR_SELECT_ANOTHER_COLONY, 1);
                SpecialXfer();
            }
            return;
        }
    }
    if (found == 1) {
        if (MeType == 0x60)
            MeType = 0x10;
        YellowBirth(MePlane, RebornX, RebornY, MeType, 0);
    } else {
        MeMode = 0;
        SetMyLife(MePlane, RebornX, RebornY, life & 0xf8, MeDir,
                  (life & 0xf8) + MeDir);
        ResetYellowVars(MePlane, RebornX, RebornY);
        SetMyHealth(100);
        GotoMyAnt();
        DoEditAndMapUpdateDraw();
        PictStrnDialog(PIC_NONE, STR_TRANSFERRED_TO_EXISTING_ANT, 1);
    }
    RestartSimulation();
}

extern int far CurYardPnt[2];
extern unsigned char far YMapPopB[12][16];
extern void far MapToYard(void);
extern void far win_ToTop(int win);
extern void far SetYardMode(int mode);
extern int far ColonyUpdateFlag;
extern void far SetMapPlane(int plane);
extern char far * far * far __based(__segname("PACK")) WindPromptStrs;
extern int far MySetCapture(int window);
extern void far MyReleaseCapture(void);
extern void far EditMessage(char far * msg, long ticks, int mode);
extern struct Rect far patchRgn;
extern int far YMapPnt[2];
extern void far XferPatch(void);

/*
 * Clear the lost patch's black population and require selection of another black colony,
 * then transfer through XferPatch; logical view and redraw state change while choosing.
 */
void far SpecialXfer(void)
{
    struct Event ev;
    int done;
    int x;
    int y;

    YMapPopB[CurYardPnt[0]][CurYardPnt[1]] = 0;
    if (!win_IsWinInFront(WIN_YARD)) {
        if (!win_IsWinOpen(WIN_YARD))
            MapToYard();
        win_ToTop(WIN_YARD);
    }
    MySetCapture(win_hwnd[25]);
    SetYardMode(YARD_VIEW_STRATEGIC);
    ColonyUpdateFlag = 1;
    SetMapPlane(MAP_PLANE_YARD);
    EditMessage(WindPromptStrs[PROMPT_SELECT_BLACK_COLONY], -2L, 1);
    done = 0;
    while (!done) {
        if (!win_GetEvent(&ev))
            continue;
        if (!win_IsWinInFront(WIN_YARD)) {
            if (!win_IsWinOpen(WIN_YARD))
                MapToYard();
            win_ToTop(WIN_YARD);
        }
        y = ev.v - mapTileRect.top;
        x = ev.h - mapTileRect.left;
        y = (y - patchRgn.top) / 10;
        x = (x - patchRgn.left + y * 10) / 28;
        if (x >= 0 && y >= 0 && x <= 11 && y <= 15) {
            if (YMapPopB[x][y]) {
                myBeginSong(SONG_RETURN_TO_ANT, 0x7e);
                YMapPnt[0] = x;
                YMapPnt[1] = y;
                XferPatch();
                done = 1;
            } else {
                myBeginSound(SND_REJECT, 0, 0x7e);
                EditMessage(WindPromptStrs[PROMPT_NO_BLACK_COLONY], 120L, 1);
            }
        } else {
            myBeginSound(SND_REJECT, 0, 0x7e);
            EditMessage(WindPromptStrs[PROMPT_OUT_OF_BOUNDS], 120L, 1);
        }
    }
    MyReleaseCapture();
    EditMessage(0L, -2L, 1);
}

extern unsigned char near monoPat;
extern int far pascal IsWindowVisible(int window);
extern void far UpdateAllWindows(void);
extern void far win_LockWin(int win);
extern void far win_SetObjBitmap(int obj, int bitmap);
extern void far win_Open(int win);
extern void far win_GetObjRect(int obj, struct Rect far *rect);
extern int far win_DrawBitMap(int x, int y, int id);
extern struct Pt far LionTrapPnts[];
extern void far win_UnlockWin(int win);
extern void far win_Close(int win);

/*
 * Show the optional timed antlion death animation and sounds, ending on input, closure or
 * the Mac-tick deadline.
 */
void far LionDialog(void)
{
    struct Rect rect;
    int captured;
    long t1;
    long t2;
    int x0;
    int y0;
    int frame;

    if (OptionStates[OPTION_EVENTS] == 0)
        return;
    win_LockWin(WIN_ANIMATION_DIALOG);
    win_SetObjBitmap(OBJ_ANIMATION_DIALOG_PICTURE, PIC_ANT_LION_DIALOG_FRAME_BASE);
    win_Open(WIN_ANIMATION_DIALOG);
    captured = MySetCapture(win_hwnd[26]);
    win_GetObjRect(OBJ_ANIMATION_DIALOG_PICTURE, &rect);
    y0 = rect.top;
    x0 = rect.left;
    myBeginSound(SND_ANT_LION_DIALOG, 0, 0x7e);
    while (!mySoundIsDone())
        ;
    frame = 1;
    t1 = MacTickCount() + 300;
    t2 = MacTickCount() + 30;
    win_FlushEvents();
    monoPat &= 0x7f;
    while (!win_Events()) {
        if (MacTickCount() >= t1)
            break;
        if (!win_IsWinOpen(WIN_ANIMATION_DIALOG))
            break;
        if (MacTickCount() >= t2) {
            t2 = MacTickCount() + 30;
            MSClipStart(win_hwnd[26]);
            if (displayType == 10)
                win_DrawBitMap(x0, y0, PIC_ANT_LION_DIALOG_FRAME_BASE + frame);
            else
                win_DrawBitMap(LionTrapPnts[frame].x + x0, LionTrapPnts[frame].y + y0, PIC_ANT_LION_DIALOG_FRAME_BASE + frame);
            MSClipEnd();
            if (frame & 1)
                myBeginSound(SND_FIGHT, 0, 0x7e);
            frame++;
            if (frame > 3)
                frame = 2;
        }
    }
    win_FlushEvents();
    win_UnlockWin(WIN_ANIMATION_DIALOG);
    if (captured && IsWindowVisible(captured))
        MySetCapture(captured);
    else
        MyReleaseCapture();
    win_Close(WIN_ANIMATION_DIALOG);
    UpdateAllWindows();
}

extern void far win_PrintfAtObj(int obj, char far *fmt, ...);
extern struct Pt __based(__segname("SIMANT_DATA_GROUP")) YellowEatPnt;
extern void far font_SetFont(int font);
extern void far DialogDone(void);
extern void far DialogWaitInit(int mode);
extern int far DialogAbortOrCont(void);

/*
 * Show optional player birth/death/eating feedback with timed waits and sounds; flush
 * input before closing.
 */
void far YellowDialog(int bitmap, int promptIndex)
{
    struct Rect rect;
    int captured;
    int x0;
    int y0;

    if (OptionStates[OPTION_EVENTS] == 0)
        return;
    win_LockWin(WIN_ANIMATION_DIALOG);
    win_SetObjBitmap(OBJ_ANIMATION_DIALOG_PICTURE, bitmap);
    win_Open(WIN_ANIMATION_DIALOG);
    captured = MySetCapture(win_hwnd[26]);
    win_GetObjRect(OBJ_ANIMATION_DIALOG_PICTURE, &rect);
    y0 = rect.top;
    x0 = rect.left;
    switch (bitmap) {
    case PIC_YELLOW_DIALOG_EATING:
        myBeginSound(SND_YELLOW_DIALOG_FIRST_EFFECT, 0, 0x7e);
        myDelay(45L);
        if (win_IsWinOpen(WIN_ANIMATION_DIALOG)) {
            MSClipStart(win_hwnd[26]);
            monoPat &= 0x7f;
            win_DrawBitMap(x0 + YellowEatPnt.x, y0 + YellowEatPnt.y, PIC_YELLOW_DIALOG_EATING_OVERLAY);
            MSClipEnd();
        }
        myBeginSound(SND_SPIDER_DIALOG_EFFECT, 0, 0x7e);
        myDelay(45L);
        break;
    case PIC_YELLOW_BIRTH_DIALOG:
        MSClipStart(win_hwnd[26]);
        font_SetFont(4);
        win_PrintfAtObj(OBJ_ANIMATION_DIALOG_PROMPT, WindPromptStrs[promptIndex + PROMPT_ANT_KILLED]);
        font_SetFont(0);
        MSClipEnd();
        /* fall through */
    case PIC_YELLOW_DEATH_DIALOG:
        if (displayType & 1) {
            MSClipStart(win_hwnd[26]);
            font_SetFont(4);
            win_PrintfAtObj(OBJ_ANIMATION_DIALOG_PROMPT, WindPromptStrs[promptIndex + PROMPT_ANT_KILLED]);
            font_SetFont(0);
            MSClipEnd();
        }
        myDelay(300L);
        break;
    }
    if (!win_Events()) {
        DialogWaitInit(3);
        while (!DialogAbortOrCont() && !win_Events())
            ;
        DialogDone();
    }
    win_FlushEvents();
    win_UnlockWin(WIN_ANIMATION_DIALOG);
    if (captured && IsWindowVisible(captured))
        MySetCapture(captured);
    else
        MyReleaseCapture();
    win_Close(WIN_ANIMATION_DIALOG);
    UpdateAllWindows();
}

extern signed char far Dx8[8];
extern signed char far Dy8[8];
extern int far GetDir(int x1, int y1, int x2, int y2);
extern void far MoveMyLife(int plane, int x, int y, int type, int dir);
extern void far EatMyFood(int kind);

/*
 * Move the player's Life footprint beside the food source, redraw Edit, then feed through
 * EatMyFood.
 */
void far DoTroph(int x, int y, int index)
{
    int newX;
    int newY;

    newX = Dx8[index] + x;
    newY = Dy8[index] + y;
    MoveMyLife(MePlane, newX, newY, MeType, GetDir(newX, newY, x, y) - 1);
    DoEditUpdateDraw();
    EatMyFood(1);
}

extern int near ELayerMode;
extern void far win_SetObjSelectedState(int obj, int state);
extern int far EditRows;
extern int far EditColumns;
extern void far InvalEuMap(int left, int top, int right, int bottom);

/*
 * Enable alarm deposition only for a surface ant, or disable it; store MeDropAlarm and
 * scent-layer selection, update the button and invalidate Edit.
 */
void far SetAlarmDropState(int state, int quiet)
{
    if (state) {
        if (MePlane == 1 && MeMode == 0) {
            ELayerMode = EDIT_SCENT_ALARM;
            win_SetObjSelectedState(0x10, state);
            MeDropAlarm = 1;
            if (quiet == 0)
                myBeginSound(SND_COMMAND_ACK, 0, 0x7e);
        } else if (quiet == 0)
            myBeginSound(SND_REJECT, 0, 0x7e);
    } else {
        MeDropAlarm = 0;
        win_SetObjSelectedState(0x10, state);
        ELayerMode = EDIT_SCENT_NONE;
        if (quiet == 0)
            myBeginSound(SND_COMMAND_ACK, 0, 0x7e);
    }
    InvalEuMap(0, 0, EditColumns, EditRows);
}

void far YellowCommand(int cmd);

/*
 * Map player command keys to context-specific ant/queen/spider actions, including stopping
 * or centering the player; return whether the key was handled.
 */
int far YellowCommandKey(int key)
{
    int handled;

    handled = 1;
    switch (key) {
    default:
        handled = 0;
        break;
    case VK_BACK:
        if (GetAsyncKeyState(VK_SHIFT) & 0x8000) {
            GotoMyAnt();
            break;
        }
        if (MeMode == 0) {
            if (MeMoveMe)
                ResetYellowVars(MePlane, MeLocX, MeLocY);
            else
                CenterAnt();
        } else if (MeMode == 1) {
            if (SuserX != MeLocX || SuserY != MeLocY) {
                SuserX = MeLocX;
                SuserY = MeLocY;
                SMode = 0;
            } else
                CenterAnt();
        }
        break;
    case VK_HOME:
        myBeginSound(SND_COMMAND_ACK, 0, 0x7e);
        GotoMyAnt();
        break;
    case '0':
    case VK_NUMPAD0:
        YellowCommand(YELLOW_CMD_TOGGLE_ALARM);
        break;
    case '1':
    case VK_NUMPAD1:
        if (MeMode == 0) {
            if (MeType == 0x40 && MeNestStarted == 0)
                YellowCommand(YELLOW_CMD_QUEEN_DROP_OR_LIFT);
            else
                YellowCommand(YELLOW_CMD_RECRUIT_FIVE);
        } else
            YellowCommand(YELLOW_CMD_SPIDER_TARGET);
        break;
    case '2':
    case VK_NUMPAD2:
        if (MeMode == 0) {
            if (MeType == 0x40 && MeNestStarted == 0)
                YellowCommand(YELLOW_CMD_QUEEN_BECOME_WORKER);
            else if (GetAsyncKeyState(VK_CONTROL) & 0x8000)
                YellowCommand(YELLOW_CMD_RECRUIT_THOUSAND);
            else
                YellowCommand(YELLOW_CMD_RECRUIT_TEN);
        } else
            YellowCommand(YELLOW_CMD_SPIDER_HUNT);
        break;
    case '3':
    case VK_NUMPAD3:
        YellowCommand(YELLOW_CMD_RELEASE);
        break;
    case '4':
    case VK_NUMPAD4:
        YellowCommand(YELLOW_CMD_RELEASE_ALL);
        break;
    case 'J':
    case 'j':
        if (!(GetAsyncKeyState(VK_TAB) & 0x8000)) {
            handled = 0;
            break;
        }
        if (MeMode == 1)
            YellowCommand(YELLOW_CMD_SPIDER_LASER);
        break;
    case 'X':
    case 'x':
        YellowCommand(YELLOW_CMD_EXCHANGE_BODY);
        break;
    }
    return handled;
}

void far YellowHelp(void);
extern void far Recruit(int count);
extern void far StartLifeTransfer(void);
extern int far TryMyDropOrLift(int plane, int x, int y);
extern void far TargetAnt(void);

/*
 * Execute recruitment/release, body exchange, alarm, queen or spider commands. Store
 * spider hunt/laser mode directly; delegated births and tool transitions own their
 * additional state effects.
 */
void far YellowCommand(int cmd)
{
    if (MeMode > 1 || IsGameOver)
        return;
    switch (cmd) {
    case YELLOW_CMD_HELP:
        YellowHelp();
        break;
    case YELLOW_CMD_RECRUIT_FIVE:
        myBeginSong(SONG_RECRUIT_FIVE, 0x7e);
        Recruit(5);
        break;
    case YELLOW_CMD_RECRUIT_TEN:
        myBeginSong(SONG_RECRUIT_TEN, 0x7e);
        Recruit(10);
        break;
    case YELLOW_CMD_RECRUIT_THOUSAND:
        myBeginSong(SONG_RECRUIT_THOUSAND, 0x7e);
        Recruit(1000);
        break;
    case YELLOW_CMD_RELEASE:
        myBeginSong(SONG_RELEASE_RECRUITS, 0x7e);
        UnRecruit(0);
        break;
    case YELLOW_CMD_RELEASE_ALL:
        myBeginSong(SONG_RELEASE_ALL_RECRUITS, 0x7e);
        UnRecruit(1);
        break;
    case YELLOW_CMD_EXCHANGE_BODY:
        StartLifeTransfer();
        break;
    case YELLOW_CMD_TOGGLE_ALARM:
        SetAlarmDropState(!MeDropAlarm, 0);
        break;
    case YELLOW_CMD_QUEEN_DROP_OR_LIFT:
        if (MePlane != 1 || TryMyDropOrLift(MePlane, MeLocX, MeLocY) == -1)
            myBeginSound(SND_REJECT, 0, 0x7e);
        break;
    case YELLOW_CMD_QUEEN_BECOME_WORKER:
        if (MePlane == 2 && MeLocY >= 3) {
            SetSimCursor(6);
            YellowBirth(MePlane, MeLocX + Dx8[MeDir ^ 4] * 2,
                        MeLocY + Dy8[MeDir ^ 4] * 2, 0x10, 1);
        } else
            myBeginSound(SND_REJECT, 0, 0x7e);
        break;
    case YELLOW_CMD_SPIDER_TARGET:
        TargetAnt();
        break;
    case YELLOW_CMD_SPIDER_HUNT:
        if (MeSMode == 7) {
            MeSMode = 0;
            myBeginSound(SND_ACCEPT, 0x56ee, 0x7e);
        } else {
            MeSMode = 7;
            myBeginSound(SND_ACCEPT, 0x2b77, 0x7e);
        }
        break;
    case YELLOW_CMD_SPIDER_LASER:
        if (MeSMode == 8) {
            MeSMode = 0;
            myBeginSound(SND_ACCEPT, 0x56ee, 0x7e);
        } else {
            MeSMode = 8;
            myBeginSound(SND_RAIN, 0, 0x7e);
        }
        break;
    }
}

extern int near rootWnd;
extern char far helpFile[];
extern int far pascal WinHelp(int window, char far *file, unsigned command, unsigned long data);

void far YellowHelp(void)
{
    unsigned long data;

    if (MeMode == 0) {
        if (MeType == 0x40)
            data = 0x00030100L;
        else
            data = 0x00010100L;
    } else
        data = 0x00020100L;
    WinHelp(rootWnd, helpFile, 1, data);
}

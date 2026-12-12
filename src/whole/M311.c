/*
 * PACK window, map and simulation tables.  The window-offset block is forty-
 * five four-coordinate rectangles, matching the 45 far draw-hook slots;
 * map limits, counters and the two table-builder callbacks remain typed.
 */
struct Rect {
    int left;
    int top;
    int right;
    int bottom;
};

typedef void (far *MakeTableProc)();

unsigned char far LionListX[10];
char far * far EggStr;
int far mapYsize;
MakeTableProc far makeb;
unsigned int far ncbSegment[10];
int far mapXsize;
int far SwarmCntB;
unsigned int far FlyAwayR;
char far * far CasteStr;
int far SpidBurpCnt;
unsigned long far LastThemeTime;
MakeTableProc far makea;
struct Rect far win_offsets[45];
unsigned int far triWidthL;
int far SwarmCentY;
struct Rect far miniMapRect;
char far EwinStr[256];

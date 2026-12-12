/*
 * Zero-initialized rendering and simulation state in PACK.  The history,
 * temporary population, help-file and draw-hook spans use the admitted array
 * element types and counts; point and string references retain their typed
 * forms even though their initial values are null or zero.
 */
struct StrPos {
    int x;
    int y;
};

typedef void (far *Hook)(void);

unsigned long far GameTime;
char far * far SpiderMsgs;
long far BAntsEaten;
int far win_numOfGroups;
int far BlkWarnHealth;
int far hScrollMax;
long far triBoundMaxD;
struct StrPos far lastStrPos;
int far StrategicModeR;
void (far * far shiftMaskPutRtn)(void);
char far * far FontNameStrs;
int far H_RPop[64];
int far RedPlane;
int far Barrier;
int far ShowPercentMode;
int far oldMusicOn;
int far YDMapFlip;
int far Cycle;
int far MeDropAlarm;
int far WantSpiderBalloon;
int far GlobalKey;
Hook far win_drawHooks[45];
int far DogPx;
int far EatCnt;
int far Scycle2;
char far helpFile[256];

/*
 * PACK combat positions, map geometry and counters.  The six balloon points
 * and three mode vertices are coordinate records, map rectangles keep four
 * edges, and callback/string slots use far pointers.
 */
struct MapPoint {
    int x;
    int y;
};

struct Rect {
    int left;
    int top;
    int right;
    int bottom;
};

typedef void (far *CopyRectProc)(void);

int far QueenBalloonCnt;
unsigned long far BFightBalloonTicks;
long far TileTotYB;
int far LastColonyPopR;
struct Rect far mapTileRect;
int far RFightBalloonIndex;
int far RainCnt;
char far * far EggMsgs;
long far TileTotXB;
struct MapPoint far modeVerts[3];
struct MapPoint far LastEggPnt;
int far custRegHandle;
int far ListIndexA;
int far popUpMenuId;
struct MapPoint far CurBalloonPnts[6];
int far BColoniesStarted;
int far MeGoalY;
int far triHeight;
unsigned int far CurCheat[4];
int far MeGoalX;
unsigned char far LionListY[10];
int far LastThemeSong;
CopyRectProc far copyRectRtn;
int far CurGameType;
int far gScrollPartCode;
long far triBoundRise;
int far RedLocY;
int far MePrevDis;
int far StargLife;
int far RedLocX;

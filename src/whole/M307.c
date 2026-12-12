/*
 * PACK's interface and yard state.  Balloon flags are six words, saved sow
 * coordinates are three words, the minimap rectangle is four coordinates,
 * and the recovered six-byte color records form forty rows.
 */
struct MiniMapRect {
    int left;
    int top;
    int right;
    int bottom;
};

struct MapPoint {
    int x;
    int y;
};

int far BlackLost;
int far CurExpTool;
struct MapPoint far LastQueenPnt;
int far RedQueens;
char far win_colors[40][6];
int far SuserY;
int far BlkQueens;
struct MiniMapRect far miniMapCursorRect;
int far win_numOfWindows;
unsigned int far JustToBeMean;
int far SCorpseBase;
int far BirdGoalY;
int far QueenBalloonIndex;
int far PillarSeg;
int far BoyPy;
int far SowSave[3];
int far OrigResFileNum;
unsigned int far CurBalloonFlags[6];
int far BirdGoalX;
int far multiplier;
int far SuserX;
int far tileBufOver;

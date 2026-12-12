/*
 * PACK editor, mode and balloon tables.  Edit rectangles and caste vertices
 * use four-edge/two-coordinate records, mode-population and NCB offsets are
 * word arrays, and sine/message/buffer links retain their far-pointer types.
 */
struct Rect {
    int left;
    int top;
    int right;
    int bottom;
};

struct MapPoint {
    int x;
    int y;
};

typedef void (far *PutTileProc)(void);

int far ncbOffset[10];
struct MapPoint far casteVerts[3];
int far ModePopR[6];
int far sizeD;
int far tileDsp;
int far RestBalloonCnt;
PutTileProc far putTileInBufRtn;
char far * far RestMsgs;
struct MapPoint far * far yardBalloonPtr;
int far sizeC;
int far H_RHeal[64];
int far RebornY;
int far RebornX;
int far FuzLocY;
int far MeMode;
int far sizeB;
int far FuzLocX;
int far MeDis;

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

int far CurEditMode;
int far win_rscVersion;
struct Rect far editTileBottom;
int far sizeA;
int far TileMassYR;
int far CurBalloonCnt;
int far ModeAuto;
int far * far FracSineTab;

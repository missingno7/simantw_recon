/*
 * Zero-initialized map and colony state in PACK.  Cursor rectangles and map
 * points use the same four-word rectangle and two-coordinate layouts used by
 * admitted callers; handle, plane and counter fields are 16-bit integers.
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

int far ListIndexR;
unsigned int far lastMapMapBuf;
int far TilesDugB;
struct MapPoint far LastRestPnt;
int far SpidRevenge;
int far LastColonyPopB;
int far WantRestBalloon;
int far CatDir;
int far ncbHead;
int far custNameStrHandle;
int far CatCycle;
struct Rect far mapCursorRect;

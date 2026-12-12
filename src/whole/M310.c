/*
 * PACK cursor, database, yard and message state.  The balloon planes and
 * message lists use six entries, the lion marker lists are ten bytes each,
 * and output-buffer and map-point records keep their recovered field shapes.
 */
struct MapPoint {
    int x;
    int y;
};

struct OutBuffer {
    int width;
    int height;
    void far *image;
};

int far H_RFood[64];
int far SimAntServerNum;
int far CurBalloonPlane[6];
struct MapPoint far CurQueenPnt;
int far TutHowLong;
int far MeSMode;
long far RAntsEaten;
int far DogDir;
int far SwarmCentX;
unsigned char far LionListT[10];
unsigned long far BoyMsgCnt;
struct MapPoint far ExpLastPnt;
int far EggBalloonCnt;
struct MapPoint far CurRestPnt;
int far tileBufNest;
unsigned char far LionListS[10];
int far mapOutBuf;
struct MapPoint far MapPnt;
struct MapPoint far CurEggPnt;
int far FilVolNum;
int far vScrollMax;
int far MeMoveMe;
struct OutBuffer far out_buffer;
int far theDDEDataH;
int far CursType;

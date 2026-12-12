/*
 * PACK yard, combat and prompt state.  RxTab/RyTab are paired 50-word
 * coordinate tables; the named map positions are two-coordinate records,
 * LionListM and the database handles retain their byte/word array forms, and
 * the current wind prompt is a 256-character buffer.
 */
struct MapPoint {
    int x;
    int y;
};

struct YardPoint {
    int x;
    int y;
};

char far CurWindPrompt[256];
int far modeAnimHandle;
struct MapPoint far EditPrevPnt;
int far db_handles[4];
int far RyTab[50];
unsigned char far LionListM[10];
struct MapPoint far CenterPnt;
struct YardPoint far CurYardPnt;
int far Starg;
int far YardCycle;
int far DogTurnCnt;
int far FootY;
int far TilesDugR;
struct MapPoint far CurFightPnt;
int far BFightBalloonIndex;
int far FootX;
char far * far ScenarioNameStrs;
int far RxTab[50];

/*
 * PACK census, balloon and colony state.  The temporary red-mode population
 * and pillar map are word arrays, six balloon messages are far string
 * pointers, and the census scratch table is a 64-entry byte table.
 */
struct MapPoint {
    int x;
    int y;
};

int far H_BFood[64];
char far * far AdviceStrs;
int far BoyIsMowing;
int far TileMassYB;
int far EatCountR;
unsigned char far TemCensus[64];
int far OrigVolNum;
int far casteAnimHandle;
int far TileMassXB;
int far LastRestPlane;
unsigned int far FlyAwayB;
int far ncbTail;
void far * far lastAddedPtr;
int far WantQueenBalloon;
char far * far CurBalloonMsgs[6];
int far CurGameTool;
long far TotalEggsDiedB;
struct MapPoint far modeKnobPnt;
int far PillarMap[6];
int far custIDStrHandle;
int far TemRModePop[20];

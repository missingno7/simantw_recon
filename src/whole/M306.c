/*
 * PACK mode, colony and prompt state.  The temporary black-mode population is
 * a 20-word array, while saved counters use their recovered 32-bit forms and
 * the named prompt tables retain far string-table pointers.
 */
struct MapPoint {
    int x;
    int y;
};

char far * far ModeStr;
int far BoyPx;
char far * far EndGameRatingStrs;
long far QueenBalloonTicks;
int far spiderTileLeft;
int far MeCrazyRot;
int far casteAnimObj;
struct MapPoint far YMapPnt;
int far DogPy;
long far OverallScore;
int far RColoniesKilled;
char far * far LoadStr;
unsigned int far TemBModePop[20];
int far oldSoundOn;

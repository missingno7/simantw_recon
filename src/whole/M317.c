/*
 * PACK population histories and simulation coordinates.  The four health/death
 * series are 64-word arrays; named map positions are two-coordinate records,
 * and timing/expiration counters retain 32-bit widths.
 */
struct BitmapSize {
    int width;
    int height;
};

struct MapPoint {
    int x;
    int y;
};

long far RAntsExpired;
int far spiderTileTop;
long far leftYSlope;
long far BirdDelay;
int far TileMassXR;
struct MapPoint far LastFightPnt;
struct MapPoint far BMapPnt;
int far LessonTemp;
int far H_BHeal[64];
struct MapPoint far AMapPnt;
int far H_PDead[64];
int far EggBalloonIndex;
int far DdPtr;
int far SimAntClientNum;
int far FoodB;
int far SaveGamePaused;
unsigned long far EditMsgDelay;
struct BitmapSize far win_sliderIconSize;

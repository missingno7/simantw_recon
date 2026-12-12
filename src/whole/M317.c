/*
 * PACK simulation coordinates and counters. Named map positions hold two
 * coordinates. The health and death series are defined with history in M7.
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
struct MapPoint far AMapPnt;
int far EggBalloonIndex;
int far DdPtr;
int far SimAntClientNum;
int far FoodB;
int far SaveGamePaused;
unsigned long far EditMsgDelay;
struct BitmapSize far win_sliderIconSize;

/*
 * This contiguous zero-initialized PACK block holds the simulation cursor,
 * colony swarm coordinates, edit state, map dimensions, and balloon/message
 * handles.  The swarm and dead-ant buffers are byte arrays; code uses words
 * for the counters, three-entry sow tables, and mode shares.  The two point
 * records and the bitmap size retain their coordinate fields.
 */
struct BitmapSize { int width; int height; };
struct MapPoint { int x; int y; };

char far SwarmXR[50];
int far RedDestX;
int far MeWarnHealth;
int far WantBFightBalloon;
char far * far * far far MwinTitle;
int far casteButtonState;
int far miniYSize;
int far MeGoalPlane;
int far SowY[3];
char far * far tileBufB;
int far LastMowY;
int far SpidOn;
struct BitmapSize far knobSize;
int far SowX[3];
int far just;
int far MeCmd;
char far * far tileBufA;
int far LastMowX;

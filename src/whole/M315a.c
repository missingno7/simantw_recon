/*
 * This contiguous zero-initialized PACK block holds the simulation cursor,
 * colony swarm coordinates, edit state, map dimensions, and balloon/message
 * handles.  The swarm and dead-ant buffers are byte arrays; code uses words
 * for the counters, three-entry sow tables, and mode shares.  The two point
 * records and the bitmap size retain their coordinate fields.
 */
struct BitmapSize { int width; int height; };
struct MapPoint { int x; int y; };

char far DeadX[100];
int far RColoniesStarted;
int far MeSteps;
struct MapPoint far lastPos;
int far modeLevels[3];
int far CurQueenPlane;
int far JustXfered;
int far AntsEatenByLions;
int far MeTargLifePlane;
char far * far * far far BFightMsgs;
int far DROPdir;
char far SwarmYR[50];
struct MapPoint far EditCentPnt;
int far SowDir[3];
int far GamePaused;
int far SwarmCntR;
int far YellowDied;
int far RedDestY;

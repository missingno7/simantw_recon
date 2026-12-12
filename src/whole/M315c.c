/*
 * This contiguous zero-initialized PACK block holds the simulation cursor,
 * colony swarm coordinates, edit state, map dimensions, and balloon/message
 * handles.  The swarm and dead-ant buffers are byte arrays; code uses words
 * for the counters, three-entry sow tables, and mode shares.  The two point
 * records and the bitmap size retain their coordinate fields.
 */
struct BitmapSize { int width; int height; };
struct MapPoint { int x; int y; };

char far SwarmYB[50];
int far StrategicModeB;
int far miniXSize;
int far MapButtStates[12];
int far TERRAINset;
int far EditRows;
int far Tindex;
unsigned int far casteLevels[3];
char far SwarmXB[50];
int far SwarmDelayR;
int far gameCycles[2];

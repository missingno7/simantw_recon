/*
 * PACK colony-life, mower and fight state.  Caste knob and tile rectangles
 * are coordinate records, error/window messages are character buffers, and
 * elapsed-life counters keep their 32-bit storage width.
 */
struct MapPoint {
    int x;
    int y;
};

struct Rect {
    int left;
    int top;
    int right;
    int bottom;
};

int far tilesInD;
long far BAntsExpired;
int far tilesInC;
int far HouseColonies;
int far toofar;
int far PillDir;
long far gScrollDirection;
int far iniDrive;
int far tilesInB;
int far CurFightPlane;
unsigned long far TimeTemp;
struct Rect far editTileRect;
int far tilesInA;
char far * far FilErrStr;
int far UDcntr;
int far WantEggBalloon;
int far MowY;
long far TotalEggsLaidB;

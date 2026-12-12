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

int far ExpCursAnimCycle;
int far MowX;
int far MeWantFood;
void far * far initialMemory;
int far LastFightPlane;
char far MwinStr[256];
int far MeTargLifeY;
int far MeTargLifeX;
int far SwarmDelayB;
int far MeTargIndex;
long far BAntsKilled;
struct MapPoint far casteKnobPnt;
int far BoyMessOn;
int far WaterTable;
unsigned int far triWidthR;
int far ListIndexB;
long far triBoundDSlope;
